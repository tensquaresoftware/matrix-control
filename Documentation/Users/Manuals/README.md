# Matrix-Control — User manuals (Typst)

## Layout

| Path | Role |
|------|------|
| `Source/theme.typ` | Shared layout / typography (`lang: "fr"` \| `"en"`) |
| `Source/Matrix-Control-Manuel-Utilisateur.typ` | French entry point |
| `Source/fr.typ` | French body |
| `Source/Matrix-Control-User-Manual.typ` | English entry point |
| `Source/en.typ` | English body (structure synced with `fr.typ`) |
| `Fonts/` | Font files (PT Sans, PT Sans Narrow, Source Code Pro, …) |
| `Screenshots/` | Manual screenshots |
| `PDF/` | Compiled manuals (+ factory patch-names PDF) |
| `compile-fr.sh` / `compile-en.sh` | Typst → PDF (version from CMake) |
| `Archives/` | Previous Markdown + Word/Pandoc pipeline |

## Compile

```bash
Documentation/Users/Manuals/compile-fr.sh
Documentation/Users/Manuals/compile-en.sh
```

Requires [Typst](https://typst.app/docs/) (`brew install typst`). Outputs:

- `PDF/Matrix-Control-Manuel-Utilisateur.pdf`
- `PDF/Matrix-Control-User-Manual.pdf`

## Notes

- No Pandoc in this path.
- French thin spaces before `; ! ? : »` apply only when `lang: "fr"`.
- Column widths live in the language body files (`fr.typ` / `en.typ`).
- Keep `en.typ` structurally aligned with `fr.typ` when editing content.
