# Webserv Configuration Reference

Quick lookup for all configuration options.

## Basic Structure

```nginx
server {
    # Server-level options
    listen 8080;
    host 127.0.0.1;
    server_name mysite;
    root ./www;
    
    # Location blocks
    location /path {
        # Location-specific options
    }
}
```

## Server-Level Options

| Option | Values | Default | Purpose |
|--------|--------|---------|---------|
| `listen` | Port number (1-65535) | - | Port to listen on |
| `host` | IP address | 0.0.0.0 | IP to bind to |
| `server_name` | String | localhost | Server identification |
| `root` | Path | ./ | Default document root |
| `index` | Filename | index.html | Default file for directories |
| `autoindex` | on / off | off | Show directory listing |
| `allow_methods` | GET POST DELETE | GET | Allowed HTTP methods |
| `error_page` | Code Path | - | Custom error pages |
| `client_max_body_size` | Bytes | - | Max request body size |

## Location Block Options

| Option | Values | Purpose |
|--------|--------|---------|
| `alias` | Path | Map to different directory |
| `root` | Path | Override server root for this location |
| `index` | Filename | Override server index for this location |
| `autoindex` | on / off | Override server autoindex |
| `allow_methods` | GET POST DELETE | Override allowed methods |
| `cgi_path` | Path(s) | Interpreter paths (space-separated) |
| `cgi_ext` | Extensions | File types to execute (.php .py .sh) |
| `upload_path` | Path | Directory to save uploads |
| `error_page` | Code Path | Location-specific error pages |

## Common Patterns

### Static Website

```nginx
server {
    listen 80;
    host 0.0.0.0;
    root ./www/html;
    index index.html;
    autoindex off;
    
    error_page 404 ./www/404.html;
    error_page 500 ./www/500.html;
}
```

### PHP Website

```nginx
server {
    listen 8080;
    root ./www;
    index index.php index.html;
    
    location ~ \.php$ {
        cgi_path /usr/bin/php-cgi;
        cgi_ext .php;
    }
}
```

### Multi-Language

```nginx
server {
    listen 8080;
    root ./www;
    
    location /php-scripts {
        cgi_path /usr/bin/php-cgi;
        cgi_ext .php;
    }
    
    location /python-scripts {
        cgi_path /usr/bin/python3;
        cgi_ext .py;
    }
    
    location /bash-scripts {
        cgi_path /bin/bash;
        cgi_ext .sh;
    }
}
```

### File Upload

```nginx
server {
    listen 8080;
    
    location /upload {
        allow_methods POST;
        upload_path ./uploads;
    }
}
```

### Directory Redirect

```nginx
server {
    listen 8080;
    root ./www;
    
    location /old {
        return 301 /new;
    }
}
```

### Multi-Site

```nginx
server {
    listen 8080;
    server_name site1.local;
    root ./www/site1;
}

server {
    listen 8080;
    server_name site2.local;
    root ./www/site2;
}

server {
    listen 8081;
    server_name site3.local;
    root ./www/site3;
}
```

### Separate API and Web

```nginx
server {
    listen 8080;
    root ./www/web;
    index index.html;
}

server {
    listen 8081;
    root ./www/api;
    
    location / {
        cgi_path /usr/bin/php-cgi;
        cgi_ext .php;
    }
}
```

### With Error Handling

```nginx
server {
    listen 8080;
    root ./www;
    
    error_page 400 ./errors/400.html;
    error_page 403 ./errors/403.html;
    error_page 404 ./errors/404.html;
    error_page 405 ./errors/405.html;
    error_page 408 ./errors/408.html;
    error_page 413 ./errors/413.html;
    error_page 415 ./errors/415.html;
    error_page 500 ./errors/500.html;
    error_page 501 ./errors/501.html;
    error_page 504 ./errors/504.html;
}
```

## CGI Interpreters

| Language | Interpreter | Extension |
|----------|-------------|-----------|
| PHP | /usr/bin/php-cgi | .php |
| Python 3 | /usr/bin/python3 | .py |
| Bash | /bin/bash | .sh |
| Java | /bin/java | .java |

Verify paths:
```bash
which php-cgi
which python3
which bash
```

## Error Codes

| Code | Meaning | When It Occurs |
|------|---------|----------------|
| 400 | Bad Request | Malformed HTTP request |
| 403 | Forbidden | No permission to access |
| 404 | Not Found | File doesn't exist |
| 405 | Method Not Allowed | HTTP method not configured |
| 408 | Request Timeout | Client didn't send full request |
| 411 | Length Required | POST without Content-Length |
| 413 | Payload Too Large | Body exceeds client_max_body_size |
| 415 | Unsupported Media Type | Wrong content type |
| 500 | Internal Server Error | Server error |
| 501 | Not Implemented | Feature not available |
| 504 | Gateway Timeout | CGI script timeout |
| 505 | HTTP Version Not Supported | Wrong HTTP version |

## HTTP Methods

| Method | Use Case | Default Allowed |
|--------|----------|-----------------|
| GET | Retrieve files, run scripts | Yes |
| POST | Upload files, submit forms | No |
| DELETE | Remove files | No |

Enable in config:
```nginx
allow_methods GET POST DELETE;
```

## File Permissions

For Webserv to serve files:
- Directories: readable (r-x)
- Files: readable (r--)
- Upload directory: writable (rwx)

```bash
chmod 755 ./www           # Directory
chmod 644 ./www/file.html # File
chmod 777 ./uploads       # Upload dir
```

## Testing

```bash
# Basic test
curl http://localhost:8080

# With headers
curl -v http://localhost:8080

# POST request
curl -X POST http://localhost:8080/upload

# File upload
curl -F "file=@myfile.txt" http://localhost:8080/upload

# DELETE request
curl -X DELETE http://localhost:8080/file.txt

# Custom header
curl -H "Content-Type: application/json" http://localhost:8080
```

## Troubleshooting Config

### Syntax Error? Run:
```bash
./webserv your-config.conf
```

If config is invalid, you'll see an error message.

### Can't Access Files?
```bash
ls -la ./www           # Check permissions
chmod 755 ./www        # Fix directory
chmod 644 ./www/*      # Fix files
```

### Port Already in Use?
```bash
lsof -i :8080          # See what's using port
kill -9 <PID>          # Kill process
```

### CGI Not Running?
```bash
which php-cgi          # Check interpreter exists
ls -la script.php      # Check file exists
chmod +x script.php    # Make executable
```

## Notes

- Paths can be relative (to where you run `./webserv`) or absolute
- Comments start with `#`
- Whitespace is flexible
- Location paths are matched exactly or as prefixes
- Configuration is case-sensitive
