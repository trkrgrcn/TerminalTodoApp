# Terminal Todo App 

A clean, interactive ToDo app that runs entirely in your terminal. Built with C++ and FTXUI, it helps you manage your daily tasks, sort them into categories, and add detailed notes without ever leaving your command line.

## What it does

- **Terminal-native UI:** Full keyboard navigation (and mouse support if that's your thing) thanks to FTXUI.
- **Custom Markdown in Descriptions:** Plain text is boring, so I added a simple markdown parser. It supports `# Headers`, `- Lists`, `**Bold text**`, and even handles ` ```code blocks``` ` with some nice styling.
- **Quick Categories:** You can filter tasks by categories using a dropdown, or quickly spin up a new category on the fly while creating a task.
- **Split Views:** Keeps your screen clean by separation—Pending tasks on one side, Completed ones on the other, and full details on the right.

## Controls

Here are the basic hotkeys to get around the app:

| Key | Action |
| :--- | :--- |
| `Arrow Keys` | Move around lists and menus |
| `Space` | Mark the selected pending task as **Done** |
| `d` | **Delete** the selected task permanently |
| `Escape` | Close / Cancel the "Add New Task" window |
| `q` | Quit the app safely |

## Project Structure

```text
├── CMakeLists.txt        # Build configuration
├── build/                # Where the compiled stuff goes
├── include/              # Header files (TodoManager, etc.)
└── src/                  # Source files (main.cpp)
```

## Getting Started

### Prerequisites
You'll need a C++17 compatible compiler, CMake (3.11+), and the FTXUI library set up on your system.

### Build and Run

Just fire up your terminal and run these commands from the project root:

```bash
# 1. Create a build folder and jump into it
mkdir -p build && cd build

# 2. Generate the build files
cmake ..

# 3. Compile the project
make

# 4. Launch the app
./TodoApp
```

## ScreenShots

<img width="1897" height="1025" alt="image" src="https://github.com/user-attachments/assets/0b1cb520-c470-4bc5-b1ef-74218ebef2e4" />

### Add New Task
<img width="1900" height="1013" alt="image" src="https://github.com/user-attachments/assets/61af8645-f69d-4c89-8016-277843fa4b5f" />


