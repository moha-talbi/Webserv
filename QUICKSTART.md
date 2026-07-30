# Webserv Quick Start Guide

Get your first website running in 5 minutes.

## 1. Build

```bash
# Clone and navigate to the project
git clone <repository-url> ~/Webserv
cd ~/Webserv

# Or if already cloned, just navigate to it
# cd /path/to/Webserv

make
```

## 2. Create Your Config

Save this as `my-site.conf`:

```nginx
server {
    listen 8080;
    host 127.0.0.1;
    root ./www;
    index index.html;
}
```

## 3. Create Content

```bash
mkdir -p www
cat > www/index.html << 'EOF'
<html>
<head><title>Hello</title></head>
<body><h1>Welcome to Webserv!</h1></body>
</html>
EOF
```

## 4. Start Server

```bash
./webserv my-site.conf
```

## 5. Test

Open browser: http://localhost:8080

Or use curl:
```bash
curl http://localhost:8080
```

## Common Tasks

### Serve PHP

```nginx
server {
    listen 8080;
    root ./www;
    
    location /scripts {
        cgi_path /usr/bin/php-cgi;
        cgi_ext .php;
    }
}
```

Create `www/scripts/hello.php`:
```php
<?php echo "Hello!"; ?>
```

### Multiple Sites

```nginx
server {
    listen 8080;
    server_name site1;
    root ./www/site1;
}

server {
    listen 8081;
    server_name site2;
    root ./www/site2;
}
```

### File Upload

```nginx
server {
    listen 8080;
    root ./www;
    
    location /upload {
        allow_methods POST;
        upload_path ./uploads;
    }
}
```

Upload with:
```bash
curl -F "file=@myfile.txt" http://localhost:8080/upload
```

Files appear in `./uploads/`

### Custom 404 Page

Create `www/errors/404.html`:
```html
<h1>Page Not Found</h1>
<p>Sorry, that page doesn't exist.</p>
```

Add to config:
```nginx
server {
    error_page 404 ./www/errors/404.html;
}
```

### Redirect

```nginx
server {
    location /old {
        return 301 /new;
    }
}
```

## Debugging

### Check Configuration

```bash
./webserv config/default.config  # Will error if syntax is wrong
```

### View Logs

Server prints to console:
```
[INFO] listening on 127.0.0.1:8080
[INFO] accept new connection
[INFO] close connection with client
```

### Test with curl

```bash
curl -v http://localhost:8080/           # Verbose output
curl -X POST http://localhost:8080/test  # POST request
curl http://localhost:8080/notfound      # 404 error
```

## Stop Server

Press `Ctrl+C` in the terminal where it's running.

## Next Steps

See README.md for:
- Complete configuration reference
- All available options
- Advanced features
- Troubleshooting guide
