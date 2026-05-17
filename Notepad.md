# Notepad Final Project Report

## Overview

This project is a Qt 6 Notepad application extended for the final OOP project. I built it as
a simple WordPad-style editor, keeping the code split into several classes so the design is
easy to explain during the demo.

The main window is implemented in `MainWindow`. It creates the menus, toolbar, editor,
status bar, file actions, formatting actions, and connects the Qt signals to slots.

## Required Feature 1: Exception Handling

I added `notepad_exception.h` with this exception hierarchy:

- `notepad_exception`
- `file_not_found_exception`
- `file_read_exception`
- `file_write_exception`

The file loading and saving code throws these exceptions when something goes wrong. The
public `open_file()` and `save_file()` slots catch `notepad_exception` and show the error
with `QMessageBox::critical(this, "Error", ...)`, so the application does not crash.

## Required Feature 2: Spell Checker

The spell checker uses `data/words.txt`, which is loaded when the program starts. The words
are stored in a `std::set<std::string>` because it gives simple and fast lookup.

I added two classes:

- `SpellChecker`: loads the dictionary, checks words, cleans words, and creates suggestions.
- `SpellCheckerHighlighter`: inherits from `QSyntaxHighlighter` and underlines misspelled
  words in red while the user types.

The right-click menu checks the word under the cursor. If the word is not in the dictionary,
the menu shows up to five suggestions. Clicking a suggestion replaces only that word.

There is also `Tools > Check Spelling...`, which runs `rehighlight()` on the document.

## Optional Features

I chose five optional features:

1. Cursor line and column indicator.
   The status bar shows the current line and column using the current `QTextCursor`.

2. Font dialog.
   `Format > Font...` opens `QFontDialog` and applies the selected font to the current
   selection or current word.

3. Text color picker.
   `Format > Text Color...` opens `QColorDialog` and applies the chosen color.

4. Recent files.
   `File > Recent Files` stores the last five opened or saved files using `QSettings`.

5. Zoom.
   `View > Zoom In`, `Zoom Out`, and `Reset Zoom` use `QTextEdit::zoomIn()` and
   `QTextEdit::zoomOut()`. The shortcuts are `Ctrl++`, `Ctrl+-`, and `Ctrl+0`.

## Other Features

The program also has the expected base features from the notepad practices:

- new/open/save/save as
- undo/redo/cut/copy/paste/select all
- uppercase/lowercase/capitalize/sentence case/swap case
- bold/italic/underline
- find and replace
- word frequency analysis
- live word and line count

## OOP Design

The project uses inheritance in the exception classes and in `SpellCheckerHighlighter`,
which derives from `QSyntaxHighlighter`. It also uses encapsulation because spell checking,
text transformation, dialogs, and the main window are separated into different files.

The implementation is intentionally not too complicated. I tried to make the code readable
and close to the topics studied in the course: classes, inheritance, exceptions, standard
containers, and Qt signals/slots.
