# FASTgram

<div align="center">

**A campus-focused social platform built with C++17 and raylib**

[Features](#features) • [Screenshots](#screenshots) • [Getting Started](#getting-started) • [Controls](#controls) • [Architecture](#architecture) • [Team](#team)

</div>

FASTgram is a desktop social networking application developed as an Object-Oriented Programming semester project at FAST-NUCES Islamabad. It provides a familiar social feed experience while covering campus-specific needs such as notices, lost-and-found posts, study groups, faculty and society accounts, and a built-in chat assistant.

The application uses raylib for the window and graphics, custom UI widgets for the interface, and local binary/text files for persistence. No database server or external account system is required.

---

## Features

- **Account types**
  - Student accounts with roll numbers
  - Faculty accounts with departments
  - Society accounts with descriptions
  - Administrator account
- **Social feed**
  - Photo, text, carousel, poll, notice, and lost-and-found posts
  - Likes, comments, pinned posts, and feed sorting
  - Image rotation and filters
- **Discovery**
  - Search for people and posts
  - Search posts by `#tag`
  - Most-liked explore grid
  - User profiles and follow requests
- **Campus tools**
  - Campus notice board
  - Lost-and-found listings
  - User-created study groups
- **Messaging**
  - Direct chats and unread-message indicators
  - Text and photo messages
  - Built-in Practice Partner chatbot for testing chats
- **Notifications and badges**
  - Follow, comment, and like notifications
  - Badge collection for profile milestones
- **User experience**
  - Resizable 480 × 820 desktop window
  - Full-screen and layout modes
  - Light and dark themes
  - Scrollable screens, modal dialogs, and toast messages
- **Local persistence**
  - Automatic save/load using files in `data/`
  - Recovery from damaged data files

## Screenshots

The project currently does not include committed application screenshots. The main interface contains:

- Login and account registration
- Home feed and explore grid
- Post creation
- Profiles and notifications
- Chats and campus groups

You can add screenshots to this section after running the application.

## Getting Started

### Requirements

- Windows
- Visual Studio 2022 or Visual Studio 2026
- C++17 or newer
- Internet access for the first build if raylib is not already downloaded

The Premake scripts download and unpack `raylib-master` automatically.

### Build with Visual Studio

1. Download or clone the repository.
2. Open a terminal or File Explorer in the project root.
3. Run the matching project-generation script:

   ```bat
   build-VisualStudio2026.bat
   ```

   For Visual Studio 2022, run:

   ```bat
   build-VisualStudio2022.bat
   ```

4. Open `Fastgram.sln`.
5. Set `Fastgram` as the startup project.
6. Select a configuration such as `Debug | x64`.
7. Press **F5** or build and run the project.

The Visual Studio configuration targets C++17 and uses raylib from `build/external/raylib-master`.

### Build with MinGW-w64

Generate the Makefiles from the project root:

```bat
cd build
premake5.exe gmake
cd ..
```

Then build and run:

```bat
mingw32-make
bin\Debug\Fastgram.exe
```

### First Launch

The login screen includes a built-in administrator account:

| Field | Value |
|---|---|
| Username | `admin` |
| Password | `admin123` |

You can also create Student, Faculty, or Society accounts through the sign-up screen. A built-in account named **Practice Partner** (`@partner`) replies in chat for testing and cannot be logged into or deleted.

## Controls

| Action | Control |
|---|---|
| Go back | `Esc` |
| Create a new post | `Ctrl + N` |
| Toggle full screen | `F11` |
| Show layout and shortcut overlay | `F1` |
| Submit text in supported screens | `Enter` |
| Add a photo or carousel image | Drag and drop an image onto the window |

The window can be resized with a minimum size of 360 × 640.

## Data and Files

The application changes the working directory to `resources/` at startup and stores application data one level above it in `data/`.

| File | Purpose |
|---|---|
| `users.dat` | Accounts and profile data |
| `posts.dat` | Posts and post metadata |
| `comments.dat` | Comments |
| `relations.dat` | Follows and follow requests |
| `notifications.dat` | User notifications |
| `chats.dat` | Chats |
| `messages.dat` | Chat messages |
| `groups.dat` | Study groups |
| `config.txt` | Application configuration |
| `tags.txt` | Tag index |
| `activity.log` | Activity records |
| `users_index.txt` | Search and account index |

The application creates `data/` if it does not exist. If a persisted file is damaged, FASTgram offers a recovery screen and renames the damaged file with a `.bad` suffix before a fresh start.

> Back up `data/` before deleting or editing files manually. Deleting the data files can reset accounts, posts, messages, and settings.

## Architecture

FASTgram follows a layered architecture:

```text
app
 └── ui
      └── services
           └── models
                └── core
```

Dependencies should flow downward:

- `core/` - time, session state, event bus, textures, drawing context, text parsing, and utility types
- `models/` - accounts, posts, comments, messages, chats, notifications, groups, and badges
- `services/` - managers, factories, search, visibility, sorting, filters, and undo actions
- `ui/screens/` - application screens and navigation
- `ui/widgets/` - reusable interface controls
- `app/` - application startup and the main loop

### Main Object-Oriented Programming Concepts

- Abstract base classes and virtual functions
- Inheritance across account, post, message, and notification families
- Template-method drawing for posts and messages
- Factory classes for accounts, posts, and notifications
- Event bus with typed listeners
- Functor-based feed sorting
- Operator overloading
- Dynamic arrays using `new[]` and `delete[]`
- Copy, assignment, and resource-management rule-of-three implementations

The main class relationships are also documented in `FASTagram Class Diagram.pdf`.

## Project Structure

```text
.
├── build/                 # Premake and raylib build dependencies
├── data/                  # Runtime accounts, posts, chats, and settings
├── resources/             # Fonts and bundled visual resources
├── src/
│   ├── app/               # Application entry point and main loop
│   ├── core/              # Shared core services and utilities
│   ├── models/            # Domain classes
│   ├── services/          # Managers, factories, and business logic
│   └── ui/                # Screens and reusable widgets
├── bin/                   # Generated executable output
├── obj/                   # Generated build files
├── build-*.bat            # Platform-specific project generators
├── Fastgram.sln           # Visual Studio solution
└── Fastgram.vcxproj       # Visual Studio project
```

## Credits

- [raylib](https://www.raylib.com/) - graphics and window library
- FAST-NUCES Islamabad - Object-Oriented Programming project context
