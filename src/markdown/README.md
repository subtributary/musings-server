# Musings Markdown Library

The Markdown library provides a simple interface to parse a Markdown file.

The flavor is CommonMark with the following differences:

 * Embedded HTML is _not_ supported.
 * Frontmatter is supported.
 * Admonitions are supported.
 * Footnotes are supported.
 * Highlight formatting (`<mark>`) is supported.
 * Insert formatting (`<ins>`) is supported.
 * Strikethrough formatting (`<del>`) is supported.


## Using the library

To start using the library, include "parser.h", then create a `Parser`.

The parser requires a `UrlTransformer`.
Its `process` function is called for every URL in the document.
The URLs passed in are not validated or unescaped;
they are exactly as they appear in the document.
If URL transforms are not needed, then implement a simple identity transformer.

To parse a document after creating a parser, use `Parser::parse`.
It returns a `ParsedDocument` structure.

The document syntax is compatible with most other parsers,
but the differences from CommonMark are detailed below.

### Frontmatter

Frontmatter must be wrapped in `---` fences at the start of the document.
It must follow the YAML 1.2 specification,
and values must be deserializable to their expected type. 

The following properties are read:

 * title — std::string
 * summary — std::string

### Admonitions

This is an example of an admonition:

```markdown
> [!TIP]
> This is a tip admonition.
```

The supported types are `caution`, `important`, `note`, `tip`, and `warning`.

### Footnotes

This is an example of footnotes:

```markdown
This is a sentence.[^sentence] Does another make it a paragraph?[^paragraph]

Or can a single sentence make a paragraph?[^paragraph]

[^sentence]: This is a simple sentence.
[^paragraph]: A paragraph does not require multiple sentences.
```

> [!IMPORTANT]
> The rendered HTML defines some ids for the footnote elements.
> The reference ids are like `footnote-reference-#-#`,
> and the footnote ids are like `footnote-#`.
> Be careful not to define these elsewhere in the page.

### Formatting extensions

These are examples of the added formats:

 * `==text==` is rendered as `<mark>text</mark>`.
 * `++text++` is rendered as `<ins>text</ins>`.
 * `~~text~~` is rendered as `<del>text</del>`.


## How it works

The main parser is a simple wrapper around frontmatter and Markdown parsers.
It splits the document into two: frontmatter and Markdown;
then it delegates the parsing to its subparsers.

The frontmatter parser uses the `yaml-cpp` library.

The Markdown parser renders HTML and extracts the title and summary.
It uses the `md4c` library.

The title and summary are plain text, so character references need resolved.
Character entity names are looked up in a generated table in "entities.cpp".
This table is generated from WHATWG specifications by `generate-entities.py`.

The main parser combines the results of the two subparsers.
If there is a conflict, the frontmatter takes priority.
