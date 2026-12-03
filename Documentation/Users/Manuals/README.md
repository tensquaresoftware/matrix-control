# Matrix-Control — User manuals (Typst)

## Layout

| Path | Role |
|------|------|
| `Source/theme.typ` | Shared layout / typography (headings, callouts, tables, cover, header/footer) |
| `Source/Matrix-Control-Manuel-Utilisateur.typ` | French entry point |
| `Source/fr.typ` | French body (wording, tables, figures) |
| `Fonts/` | Font files (PT Sans, PT Sans Narrow, Source Code Pro) |
| `Screenshots/` | Manual screenshots |
| `PDF/` | Compiled manuals (+ factory patch-names PDF) |
| `compile-fr.sh` | Typst → PDF |
| `Archives/` | Previous Markdown + Word/Pandoc pipeline |

## Compile (French)

```bash
Documentation/Users/Manuals/compile-fr.sh
```

Requires [Typst](https://typst.app/docs/) (`brew install typst`). Output:

`PDF/Matrix-Control-Manuel-Utilisateur.pdf`

## Notes

- No Pandoc in this path.
- Column widths: `table(columns: …)` in `Source/fr.typ` (helpers can move into `theme.typ`).
- English Typst source is not migrated yet; EN Markdown remains under `Archives/Markdown/`.
