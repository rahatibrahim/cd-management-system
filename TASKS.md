# CD Management System - Development Tasks

> **Status:** Phase 3 Complete ✅ | Working on Phase 4

## **Phase 1: Foundation & Data Structures** ✅
1. ✅ **Define data structures** for Album and Track in header files
2. ✅ **Create basic project structure** (folders: src/, include/, data/)
3. ✅ **Set up main.c** with basic program skeleton

## **Phase 2: Core Data Management** ✅
4. ✅ **Implement Album operations** (create, read, update, delete)
5. ✅ **Implement Track operations** (create, read, update, delete)
6. ✅ **Create memory management functions** (allocate/free dynamic arrays)
7. ✅ **Link tracks to albums** (establish parent-child relationship)

## **Phase 3: User Interface** ✅
8. ✅ **Design main menu system** (register, modify, delete, search, save/load, exit)
9. ✅ **Create input validation functions** (check user inputs)
10. ✅ **Implement album management menu** (add/edit/delete albums)
11. ✅ **Implement track management menu** (add/edit/delete tracks)
12. ✅ **Reorganize UI code structure** (split into separate files for better maintainability)

## **Phase 4: File Operations**
12. ✅**Create CSV writing functions** (save albums and tracks)
13. ✅**Create CSV reading functions** (load albums and tracks)
14. **Handle file I/O errors** (file not found, permissions, etc.)
15. **Test save/load functionality** with sample data

## **Phase 5: Search Functionality**
16. **Implement search by album evaluation** (find albums with specific ratings)
17. **Implement search by track evaluation** (find tracks with specific ratings)
18. **Display search results** in formatted output

## **Phase 6: Testing & Polish**
19. **Create sample test data** for demonstration
20. **Test all CRUD operations** thoroughly
21. **Add error handling** and user-friendly messages
22. **Code cleanup and documentation**

<br>

## Project Structure

```
CD Management System/
│
├── README.md                   # Project documentation
├── main.c                      # Main program entry point
├── Makefile                    # Build configuration (optional)
│
├── src/                        # Source files
│   ├── cd_manager.c            # Core CD management functions
│   ├── csv_handler.c           # CSV file operations
│   ├── search.c                # Search functionality
│   └── ui/                     # UI components
│       ├── menu.c              # Menu display functions
│       ├── input.c             # Input validation and helper functions
│       ├── album_ui.c          # Album-related UI functions
│       ├── track_ui.c          # Track-related UI functions
│       └── common_ui.c         # Common UI utilities (pause, clear, etc.)
│
├── include/                    # Header files
│   ├── cd_manager.h            # CD data structures and function declarations
│   ├── csv_handler.h           # CSV operations declarations
│   ├── search.h                # Search function declarations
│   ├── menu.h                  # Menu display function declarations
│   ├── input.h                 # Input validation and helper function declarations
│   ├── album_ui.h              # Album-related UI function declarations
│   ├── track_ui.h              # Track-related UI function declarations
│   └── common_ui.h             # Common UI utility declarations
│
├── data/                       # Data storage
│   ├── albums.csv              # Album data storage
│   └── tracks.csv              # Track data storage
│
└── build/                      # Compiled files (created during build)
    └── cd_management.exe       # Final executable
```
