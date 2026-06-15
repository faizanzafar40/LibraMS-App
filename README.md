# LibraMS

A text-mode library management system I wrote in C for the Windows console.

I built LibraMS to manage a small library's book catalogue from a single
keyboard-driven menu: I can add, delete, search, list, and edit book records,
all kept in a binary data file and protected behind an admin password. It runs
entirely in the console, using the Windows console API to position the cursor,
colour the screen, and draw the menus with box-drawing characters.

## Built with

- **C** (C89/C90-style, single executable)
- **Win32 console API** (`windows.h`) for cursor positioning, colours, and screen control
- **`conio.h`** for unbuffered keyboard input (`getch`)
- **Visual Studio 2013** (platform toolset v120) — the project I build with

## Features

- **Admin login** — on first run I set an admin password; on later runs I have to enter it. I can also change it from the menu.
- **Add books** — pick a category (Arts, Economics, Engineering, History, Humanities, Science) and enter the book's ID, name, author, quantity, price, and rack number.
- **Delete books** — remove a book by ID.
- **Search books** — look a book up by ID or by name.
- **View list** — print the whole catalogue as a table.
- **Edit records** — update the details of an existing book.
- Records persist between runs in a binary file (`Record.dat`), and the password lives in `password.dat`.

## Sample

LibraMS is an interactive console app, so it's best seen running. Drop a
screenshot of the main menu here:

```
docs/screenshot-main-menu.png
```

<!-- ![Main menu](docs/screenshot-main-menu.png) -->

## Prerequisites

- Windows
- One of:
  - **Visual Studio 2013 or later** with the C++ desktop workload, or
  - a **MinGW-w64 / MSYS2 GCC** toolchain for the command-line build.

## Build and run

### Visual Studio

1. Open `msvc/LibraMS.sln`.
2. Build the solution (Debug or Release, Win32).
3. Run it from the IDE, or launch the produced executable.

### Command line (MinGW/MSYS2)

```sh
make
./librams.exe
```

On first launch the app asks me to set an admin password; after that it asks me
to sign in. The book catalogue (`Record.dat`) and the password file
(`password.dat`) are created in the working directory the first time they're
needed.

## Project structure

```
LibraMS/
├── src/
│   ├── main.c     # entry point, the main menu loop, and shared global state
│   ├── menu.h     # main-menu declaration (the program's hub)
│   ├── ui.c/.h    # console + input helpers: cursor, colours, password entry, panels
│   ├── auth.c/.h  # admin sign-up / sign-in / change-password
│   ├── books.c/.h # catalogue operations: add, delete, search, view, edit
│   └── book.h     # the BOOK record type and shared globals
├── msvc/          # Visual Studio 2013 solution and project files
├── Makefile       # MinGW/MSYS2 command-line build
└── LICENSE
```

The catalogue is stored as a flat file of fixed-size `BOOK` structs. Each
feature streams through that file one record at a time, which keeps the storage
layer about as simple as it can be and is what got me comfortable with binary
file I/O in C.

## Context

This started as one of my early C projects, written to get hands-on with
structured file storage, the Windows console API, and breaking a program into
modules. I keep it around as a record of where I started and because the
menu-driven design is still a clean little example of a self-contained console
app.

## License

LibraMS is released under the [MIT License](LICENSE).
