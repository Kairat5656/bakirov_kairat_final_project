# Simple Notepad Project

Final OOP project: a small Qt 6 WordPad-like editor.

## Build

```powershell
cmake -S . -B build
cmake --build build
```

Run the executable from the project directory so relative paths such as `data/words.txt`
and `data/images/bold.svg` work correctly.

## Main Features

- File operations: new, open, save, save as.
- Edit operations: undo, redo, cut, copy, paste, select all.
- Text transforms: uppercase, lowercase, capitalize, sentence case, swap case.
- Formatting: bold, italic, underline, font selection, text color.
- Find / Replace dialog.
- Word Frequency dialog.
- Spell checker with red underline and right-click suggestions.
- Recent files, zoom, and cursor line/column status.
