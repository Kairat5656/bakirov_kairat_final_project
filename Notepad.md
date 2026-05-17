# Notepad project report

## General description

For my final project I made a small Notepad application using Qt 6. It is not only a plain
text editor, because it also has some formatting, spell checking, find/replace, and several
extra tools.

The main class is `MainWindow`. It creates the text editor, menu bar, toolbar, status bar,
and connects menu actions to the functions that do the work.

## Exception handling

I added the file `notepad_exception.h`. It has a base exception class:

- `notepad_exception`

And three more specific exceptions:

- `file_not_found_exception`
- `file_read_exception`
- `file_write_exception`

These exceptions are used in file opening and saving. For example, if the file does not
exist or cannot be written, the program throws an exception. Then `open_file()` or
`save_file()` catches it and shows a `QMessageBox` with the title `Error`.

I used this so file errors are handled in one clear way and the program does not just crash.

## Spell checker

The spell checker loads words from `data/words.txt` when the program starts. I store the
words in a `std::set<std::string>`, because checking if a word exists is simple with a set.

There are two main classes for this part:

- `SpellChecker` loads the dictionary, checks words, and gives suggestions.
- `SpellCheckerHighlighter` inherits from `QSyntaxHighlighter` and underlines wrong words
  in red.

When the user types, wrong words are underlined automatically. There is also
`Tools > Check Spelling...`, which runs the highlighting again.

For the right-click menu, the program checks the word under the cursor. If the word is not
in the dictionary, it shows up to five suggestions. When the user clicks a suggestion, that
word is replaced in the editor.

The suggestions are not perfect like in Microsoft Word, but they are enough for this project.
I compare words with a simple edit distance idea and show close words from the dictionary.

## Optional features

I implemented five optional features.

1. Cursor line and column

The status bar shows the current line and column. It updates when the cursor moves.

2. Font dialog

`Format > Font...` opens `QFontDialog`. The chosen font is applied to the selected text, or
to the current word if nothing is selected.

3. Text color

`Format > Text Color...` opens `QColorDialog`. It changes the color of the selected text.

4. Recent files

`File > Recent Files` shows the last five opened or saved files. I used `QSettings` for this,
so the list is still there after restarting the program.

5. Zoom

The View menu has Zoom In, Zoom Out, and Reset Zoom. I used `QTextEdit::zoomIn()` and
`QTextEdit::zoomOut()` for this. The shortcuts are `Ctrl++`, `Ctrl+-`, and `Ctrl+0`.

## Other editor features

The program also supports the normal notepad features:

- New, Open, Save, Save As
- Undo, Redo, Cut, Copy, Paste, Select All
- Uppercase, Lowercase, Capitalize, Sentence Case, Swap Case
- Bold, Italic, Underline
- Find / Replace
- Word Frequency
- Word and line count in the status bar

## OOP topics used

This project uses several OOP ideas from the course:

- Classes are used to separate different parts of the program.
- Inheritance is used in the exception hierarchy.
- Inheritance is also used in `SpellCheckerHighlighter`, which extends `QSyntaxHighlighter`.
- Encapsulation is used because spell checking logic is inside `SpellChecker`, not directly
  mixed into all the UI code.
- Exceptions are used for file errors.

I tried to keep the code understandable and not make it more complicated than needed.
