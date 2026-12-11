# Blog Engine

A personal blog engine built from scratch using **C**, with the goal of understanding how web servers and backend applications work internally.

This project is an exploration of low-level web development: handling HTTP requests, implementing routing, managing memory, interacting with a database, and generating HTML on the server.

It is a learning project, not a production-ready web framework.

## Features

### HTTP Server
- TCP socket-based HTTP server.
- HTTP request parsing.
- HTTP response generation with status codes and content types.
- Multiple client connections using `select()`.

### Routing
- Static route registration.
- Dynamic route matching using POSIX regular expressions.
- HTTP method matching for dynamic routes.
- Separate handling for API routes and static files.

### Database
- SQLite integration.
- Repository pattern for database operations.
- Separate repositories for posts, tags, users, and post-tag relationships.

### Server-Side Rendering
- HTML generation directly in C.
- Dynamic rendering of blog posts.
- HTML templates and frontend assets.
- CSS and JavaScript integration.

### API
- JSON response serialization.
- API endpoints for retrieving posts.
- HTTP status code handling.

### Custom Data Structures

Implemented from scratch:
- HashMap (with separate chaining and resizing).
- Dynamic Array.
- Stack.

### Utilities
- Manual `.env` file parsing.
- Configuration management.
- Logging system.
- File handling utilities.
- JSON serialization.
- Markdown parsing using MD4C.

## Project Structure

```text
blog-engine/
│
├── src/
│   ├── context/             # Application context
│   ├── controller/          # HTTP controllers
│   │   ├── home/
│   │   └── post/
│   ├── dto/                 # Data transfer objects
│   ├── http/                # HTTP parsing and responses
│   ├── include/             # Application headers
│   ├── json_serialization/  # JSON serialization
│   ├── md_parser/           # Markdown parsing
│   ├── router/              # Routing system
│   ├── server/              # TCP server
│   ├── service/             # Business logic
│   ├── static/              # Static files and templates
│   └── main.c
│
├── shared/
│   ├── config/              # Configuration management
│   ├── db/                  # Database connection
│   ├── libs/                # Third-party libraries
│   ├── logger/              # Logging
│   ├── repository/           # Database repositories
│   ├── utils/
│   │   ├── hashmap/
│   │   ├── dynamic_array/
│   │   └── stack/
│   └── lib/                 # Compiled static libraries
│
├── public/
│   ├── archive/             # Markdown content
│   └── template/            # Frontend templates and styles
│
├── tools/
│   ├── importer/            # Content importer
│   └── .env.example
│
└── docs/
```

## Architecture

The application follows a layered architecture to separate responsibilities.

```text
             HTTP Request
                  |
                  v
              HTTP Server
                  |
                  v
                Router
                  |
                  v
              Controller
                  |
                  v
               Service
                  |
                  v
              Repository
                  |
                  v
                SQLite
```

- **Server:** Handles client connections and HTTP requests.
- **Router:** Matches incoming requests to registered handlers.
- **Controller:** Handles requests and builds responses.
- **Service:** Contains application/business logic.
- **Repository:** Handles database operations.
- **Database:** Stores application data using SQLite.

## Registered Routes

The currently registered routes include:

| Method | Endpoint | Description |
|---|---|---|
| GET | `/home` | Renders the home page |
| GET | `/api/posts/:id` | Retrieves a post by ID as JSON |

The dynamic API route uses regular-expression matching.

## Requirements

- GCC
- GNU Make
- Linux or another POSIX-compatible environment
- Standard C development tools

SQLite and the other included libraries are bundled in the repository.

## Configuration

The application supports configuration through a `.env` file.

Create a `.env` file in the project root:

```env
BLOG_DB_PATH=./shared/db/blogdbV2.db
BLOGS_PATH=./public
BLOGS_ARCHIVE=./public/archive
```

Additional configuration variables supported by the configuration loader include:

```env
CSS_PATH=./src/static/template/css
JS_PATH=./src/static/template/js
IMGS_PATH=./public/images
HTML_PATH=./src/static/template/html
LOG_FILE=blog.log
```

The configuration loader searches for `.env` in several common locations and falls back to environment variables when no configuration file is found.

Paths are relative to the application's working directory.

## Building

Clone the repository:

```bash
git clone https://github.com/Nasr100/blog-engine.git
cd blog-engine
```

Build the shared libraries and application:

```bash
make -C src full
```

This builds the shared static libraries first, then compiles the application.

## Running

From the project root:

```bash
./src/blog_engine
```

The server is configured to listen on port `8081`.

You can access the application at:

```text
http://localhost:8081/home
```

Example API request:

```bash
curl http://localhost:8081/api/posts/1
```

## Learning Objectives

The main purpose of this project is to understand the internal mechanisms behind backend development.

Some of the concepts explored during development:

- TCP sockets and HTTP communication.
- Memory allocation and ownership in C.
- Data structures and their implementations.
- Routing and request handling.
- Database abstraction and SQL operations.
- Separation of concerns and application architecture.
- Server-side rendering.
- JSON serialization.

## Current Status

The project is functional and under development.

Testing, memory management improvements, error handling, and additional features are areas for further improvement.

This project is developed for educational purposes and is not intended for production use.

## Author

**Nasrallah**

Computer Science Student | Backend Development | C Programming

GitHub: [@Nasr100](https://github.com/Nasr100)
