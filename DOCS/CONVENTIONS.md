# Coding Conventions
This document outlines the coding conventions and best practices to be followed in this project. Adhering to these conventions helps maintain code quality, readability, and consistency across the codebase.

| Convention | Description | Example |
|------------|-------------|---------|
| **Defintions** | Use `#define` for constant values and macros. | `#define MAX_PLAYERS 4` |
| **Function Naming** | Any word should be capitalized. Use camel case for multi-word function names. | `void InitializeGame();` |
| **Variable Naming** | Use camel case for variable names. Start with a lowercase letter. | `int playerScore;` |
| **File Naming** | Use lowercase letters with underscores for file names. | `game_utils.c` |
| **Indentation** | Use 4 spaces for indentation. Avoid using tabs. | ```c\nif (condition) {\n    // code\n}``` |
| **Braces** | Place opening braces on the same line as the control statement. | ```c\nif (condition) {\n    // code\n}``` |
| **Comments** | Use `//` for single-line comments and `/* */` for multi-line comments. | `// This is a single-line comment` |
| **Line Length** | In retrospect, we don't care about line length. Just make sure it's readable. | N/A |
| **Whitespace** | Use whitespace to improve readability. Avoid trailing whitespace. | N/A |
| **Explaining Code** | Always explain non-obvious code with comments. | ```c\n// Calculate the player's score based on time and actions\nplayerScore = calculateScore(timeElapsed, actionsPerformed);``` |
| **Header Files** | Include header guards in all header files to prevent multiple inclusions. | ```c\n#ifndef GAME_UTILS_H\n#define GAME_UTILS_H\n// Declarations\n#endif // GAME_UTILS_H``` |
| **Root Header Files** | All root header files should include a brief description of the file's purpose at the top. | ```c\n/**\n * game_utils.h\n *\n * This file contains utility functions for game management.\n */``` |
| **Function Documentation** | Document all functions with a brief description of their purpose, parameters, and return values. | ```c\n/**\n * Initializes the game state.\n *\n * @param level The starting level of the game.\n * @return 0 on success, -1 on failure.\n */\nint InitializeGame(int level);``` |
| **Util Folder** | Place all utility functions in a dedicated `util` folder to keep the codebase organized. *DO NOT HAVE C FILES IN THE UTIL DIRECTORY* | `util/math_utils.c` |

## Additional Guidelines
- Follow the project's overall architecture and design patterns.
- Regularly review and refactor code to improve quality and maintainability.
- Use version control effectively, with clear and descriptive commit messages.
- Optional, but encouraged: Write documentation in Markdown format for any new modules or significant changes. This way it can be easily added to the DOCS folder.
- Participate in code reviews to ensure adherence to these conventions and share knowledge among team members.

By following these coding conventions, we can ensure a high-quality codebase that is easy to read, maintain, and extend. Thank you for your cooperation!