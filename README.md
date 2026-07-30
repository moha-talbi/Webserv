
# Webserv - A Lightweight HTTP Server

Webserv is a C++98 HTTP webserver inspired by Nginx. It's designed to be lightweight, fast, and easy to configure. Whether you're hosting a static website, running server-side scripts, or building a small web application, Webserv provides a simple alternative to traditional web servers.

## What Can It Do?

Webserv supports the core features you'd expect from a modern web server:

- **Serve static files** - HTML, CSS, JavaScript, images, and more
- **Run server-side scripts** - PHP, Python, Bash, Java (with CGI)
- **Directory listing** - Optionally show directory contents
- **File uploads** - Handle multipart form data uploads
- **URL routing** - Match requests to different directories
- **Custom error pages** - Display nice 404, 500, and other error pages
- **Redirects** - Send visitors to different URLs (301, 302, 307, 308)
- **Multiple servers** - Run multiple sites on different ports
- **Connection management** - Handle thousands of concurrent connections

## Getting Started

### Prerequisites

You need:
- A Linux/Unix system
- C++98 compiler (g++)
- Make
- CGI interpreters (optional): PHP-CGI, Python 3, Bash

### Installation

1. **Clone the repository**:
   ```bash
   git clone <repository-url> ~/Webserv
   cd ~/Webserv
   ```
   
   You can clone it to any directory you prefer. Just replace `~/Webserv` with your preferred path.

2. **Build the project**:
   ```bash
   make
   ```
   
   This creates a `webserv` executable in the current directory.

### Run the Server

```bash
# Use default configuration
./webserv

# Or specify a custom config file
./webserv config/website.config
```

You'll see output like:
```
[INFO] listening on 127.0.0.1:8080
[INFO] listening on 127.0.0.1:5137
```

Now visit http://127.0.0.1:8080 in your browser!

## Configuration

Configuration is done through simple text files, similar to Nginx. By default, the server looks for `config/default.config`.

### Basic Configuration

Create a file like `my-server.config`:

```nginx
server {
    listen 8080;
    host 127.0.0.1;
    server_name localhost;
    
    root ./www/mysite;
    index index.html;
    
    autoindex on;
    allow_methods GET POST DELETE;
    
    error_page 404 ./error_pages/404.html;
}
```

Then run: `./webserv my-server.config`

### Configuration Options

#### Server-level Settings

| Option | Example | Description |
|--------|---------|-------------|
| `listen` | `8080` | Port number to listen on |
| `host` | `127.0.0.1` | IP address to bind to |
| `server_name` | `localhost` | Server name (for routing) |
| `root` | `./www/site` | Default directory for static files |
| `index` | `index.html` | Default file to serve in directories |
| `autoindex` | `on` or `off` | Show directory listing if no index file |
| `allow_methods` | `GET POST DELETE` | Allowed HTTP methods |
| `error_page` | `404 ./errors/404.html` | Custom error page file |

#### Location Blocks

A location block handles requests to a specific URL path:

```nginx
server {
    listen 8080;
    root ./www;
    
    location /blog {
        root ./content/blog;
        index index.html;
        autoindex off;
    }
    
    location /api {
        allow_methods GET POST;
    }
    
    location /cgi-bin {
        cgi_path /usr/bin/php-cgi /bin/python3;
        cgi_ext .php .py;
    }
}
```

| Option | Example | Description |
|--------|---------|-------------|
| `alias` | `/var/www/other-site` | Map location to a different directory |
| `root` | `./my-folder` | Directory for this location |
| `index` | `main.html` | Default file for directories |
| `autoindex` | `on` or `off` | Show directory listing |
| `allow_methods` | `GET POST` | Methods allowed for this location |
| `cgi_path` | `/usr/bin/php-cgi` | Interpreter path for CGI scripts |
| `cgi_ext` | `.php .py` | File extensions to execute as CGI |
| `upload_path` | `./uploads` | Directory to save uploaded files |

## Common Use Cases

### Static Website

```nginx
server {
    listen 80;
    host 0.0.0.0;
    server_name example.com;
    
    root ./www/html;
    index index.html;
    autoindex off;
    
    error_page 404 ./www/html/404.html;
}
```

### PHP Website

```nginx
server {
    listen 8080;
    root ./www;
    index index.php index.html;
    
    location / {
        allow_methods GET POST;
    }
    
    location ~ \.php$ {
        cgi_path /usr/bin/php-cgi;
        cgi_ext .php;
    }
}
```

### File Upload Service

```nginx
server {
    listen 9000;
    root ./www;
    
    location /upload {
        allow_methods POST;
        upload_path ./uploads;
    }
}
```

Then users can upload files with:
```bash
curl -F "file=@document.pdf" http://localhost:9000/upload
```

### URL Redirect

```nginx
server {
    listen 8080;
    root ./www;
    
    location /old-page {
        return 301 /new-page;
    }
}
```

### Multiple Sites

```nginx
server {
    listen 8080;
    server_name site1.local;
    root ./www/site1;
    index index.html;
}

server {
    listen 8081;
    server_name site2.local;
    root ./www/site2;
    index index.html;
}
```

Run with: `./webserv config/multi-site.config`

## Running CGI Scripts

Webserv can execute server-side scripts using CGI (Common Gateway Interface).

### PHP Example

Configure:
```nginx
location /scripts {
    cgi_path /usr/bin/php-cgi;
    cgi_ext .php;
}
```

Create `www/scripts/hello.php`:
```php
<?php
echo "Hello, " . htmlspecialchars($_GET['name'] ?? 'World') . "!";
?>
```

Visit: http://localhost:8080/scripts/hello.php?name=John

### Python Example

Configure:
```nginx
location /api {
    cgi_path /usr/bin/python3;
    cgi_ext .py;
}
```

Create `www/api/data.py`:
```python
#!/usr/bin/env python3
print("Content-Type: application/json\n")
print('{"message": "Hello from Python"}')
```

Visit: http://localhost:8080/api/data.py

## File Upload Feature

### Default Behavior (Like Nginx)

By default, the server forwards file uploads to your CGI script (PHP, etc.), just like Nginx does:

```nginx
server {
    location /upload {
        cgi_path /usr/bin/php-cgi;
        cgi_ext .php;
    }
}
```

Your PHP script handles the upload using `$_FILES`.

### Server-Side Upload Handling

For cases where you don't have a backend to handle uploads, use `upload_path`:

```nginx
server {
    location /files {
        upload_path ./uploads;
        allow_methods POST;
    }
}
```

The server will:
1. Receive multipart form data
2. Parse the uploaded file
3. Save it to `./uploads` directory
4. Skip CGI execution

Users upload with:
```bash
curl -F "file=@photo.jpg" http://localhost:8080/files
```

Files appear in `./uploads/photo.jpg`

**Note**: Only one upload method is used per request. If `upload_path` is set, CGI is not executed.

## HTTP Methods

The server supports three HTTP methods (like most web servers):

| Method | What It Does |
|--------|-------------|
| **GET** | Retrieve files, execute scripts |
| **POST** | Upload files, submit forms |
| **DELETE** | Remove files from the server |

Control which methods are allowed:
```nginx
server {
    allow_methods GET POST;  # DELETE not allowed
}

location /api {
    allow_methods GET POST DELETE;
}
```

## Troubleshooting

### Server won't start
- Check the config file syntax
- Verify port isn't already in use: `lsof -i :8080`
- Ensure you have permission to bind to the port (ports < 1024 need sudo)

### 404 errors when files exist
- Verify the `root` path is correct and absolute or relative to where you run the server
- Check file permissions: `ls -la`
- Ensure `index` directive matches your index file name

### CGI scripts not running
- Confirm the interpreter path exists: `which php-cgi`
- Check file extension is in `cgi_ext`: `.php` must be listed
- Verify the script has execute permission: `chmod +x script.php`

### Custom error pages not showing
- Verify error page file exists
- Check permissions on the error page file
- Path is relative to where the server runs

### Connection refused
- Server may not be running, or wrong port
- Firewall may be blocking the port
- Another service using the port

## Project Structure

```
Webserv/
├── main.cpp              # Entry point
├── Makefile              # Build configuration
├── README.md             # This file
├── config/               # Configuration files
│   ├── default.config    # Default configuration
│   ├── website.config    # Website example
│   └── dashboard.config  # Dashboard example
├── www/                  # Website content
│   ├── static-pages/     # HTML, CSS, JS
│   ├── cgi-files/        # PHP, Python scripts
│   └── uploads/          # Uploaded files
├── error_pages/          # Error HTML pages
├── src/                  # Core server code
├── http_handle/          # HTTP protocol handling
└── src/config/           # Config file parsing
```

## Building from Source

### Clean Build

```bash
make clean    # Remove compiled files
make          # Recompile
```

### Development Build

The Makefile uses strict compilation flags:
```bash
-std=c++98 -Wall -Wextra -Werror
```

This catches potential bugs at compile time. If you're modifying code, watch for warnings.

## Performance Tips

- Use `autoindex off` when not needed (saves resources)
- Keep CGI scripts fast
- Place frequently-accessed files in `root` directory
- Use `error_page` for custom error handling

## Known Limitations

- Written in C++98 (compatible with older systems)
- Single-threaded architecture (handles concurrent connections with poll)
- No HTTPS/TLS support
- No built-in PHP module (uses CGI instead)

## Contributing

This is a 42 school project. Modifications are welcome for learning purposes.

## License

Educational project. Use freely for learning and non-commercial purposes.