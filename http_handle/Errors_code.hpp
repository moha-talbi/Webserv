#ifndef ERRORS_CODE_HPP
#define ERRORS_CODE_HPP

// #define ERROR_404 "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n  <meta charset=\"UTF-8\">\n  <title>404 Not Found</title>\n  <style>\n    body {\n      font-family: Arial, sans-serif;\n      text-align: center;\n      padding: 50px;\n      background-color: #f2f2f2;\n    }\n    h1 {\n      font-size: 48px;\n      color: #333;\n    }\n    p {\n      font-size: 18px;\n      color: #666;\n    }\n  </style>\n</head>\n<body>\n  <h1>404</h1>\n  <p>Oops! The page you're looking for doesn't exist.</p>\n</body>\n</html>";
// #define ERROR_404 "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n  <meta charset=\"UTF-8\">\n  <title>404 Not Found</title>\n  <style>\n    body {\n      font-family: Arial, sans-serif;\n      text-align: center;\n      padding: 50px;\n      background-color: #f2f2f2;\n    }\n    h1 {\n      font-size: 48px;\n      color: #333;\n    }\n    p {\n      font-size: 18px;\n      color: #666;\n    }\n  </style>\n</head>\n<body>\n  <h1>404</h1>\n  <p>Oops! The page you're looking for doesn't exist.</p>\n</body>\n</html>";

// #define ERROR_404 "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n    <meta charset=\"UTF-8\">\n    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.1\">\n    <title>404 Not Found</title>\n    <style>\n        body {font-family: -apple-system, BlinkMacSystemFont, \"Segoe UI\", Roboto, Helvetica, Arial, sans-serif;\nbackground: #fafafa;\ncolor: #333;\nmargin: 0;\npadding: 0;\ndisplay: flex;\njustify-content: center;\nalign-items: center;\nheight: 100vh;\ntext-align: center;}\n        .container {max-width: 600px;\npadding: 2rem;}\n        .error-code {font-size: 6rem;\nfont-weight: 800;\nmargin: 0;\nline-height: 1;\ncolor: #000;\nletter-spacing: -0.05em;}\n        .error-message {font-size: 2rem;\nfont-weight: 400;\nmargin: 1rem 0 0;\nline-height: 1.3;}\n        .error-description {font-size: 1.25rem;\nline-height: 1.6;\ncolor: #666;\nmargin: 1.5rem auto;\nmax-width: 30em;}\n        @media (max-width: 600px) {\n            .error-code {font-size: 4rem;}\n            .error-message {font-size: 1.5rem;}\n            .error-description {font-size: 1rem;}\n        }\n    </style>\n</head>\n<body>\n    <div class=\"container\">\n        <h1 class=\"error-code\">404</h1>\n        <h2 class=\"error-message\">Page not found</h2>\n        <p class=\"error-description\">We couldn't find the page you're looking for.</p>\n    </div>\n</body>\n</html>"
#define ERROR_400 "<!DOCTYPE html>\n<html>\n<head>\n<title>400 Bad Request</title>\n</head>\n<body>\n<center><h1>400 Bad Request</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_404 "<!DOCTYPE html>\n<html>\n<head>\n<title>404 Not Found</title>\n</head>\n<body>\n<center><h1>404 Not Found</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_403 "<!DOCTYPE html>\n<html>\n<head>\n<title>403 Forbidden</title>\n</head>\n<body>\n<center><h1>403 Forbidden</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_405 "<!DOCTYPE html>\n<html>\n<head>\n<title>405 Method Not Allowed</title>\n</head>\n<body>\n<center><h1>405 Method Not Allowed</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_408 "<!doctype html>\n <html> \n<head> \n <title>408 Gateway timeout</title> \n</head >\n <body> \n <center><h1>408 Request Timeout</h1></center> \n <hr /> <center>mginx</center> \n </body> \n </html> "
#
#define ERROR_411 "<!DOCTYPE html>\n<html>\n<head>\n<title>411 Length Required</title>\n</head>\n<body>\n<center><h1>411 Length Required</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_413 "<!DOCTYPE html>\n<html>\n<head>\n<title>413 Payload Too Large</title>\n</head>\n<body>\n<center><h1>413 Payload Too Large</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_415 "<!DOCTYPE html>\n<html>\n<head>\n<title>415 Unsupported Media Type</title>\n</head>\n<body>\n<center><h1>415 Unsupported Media Type</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_500 "<!DOCTYPE html>\n<html>\n<head>\n<title>500 Internal Server Error</title>\n</head>\n<body>\n<center><h1>500 Internal Server Error</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"
#define ERROR_501 "<!DOCTYPE html>\n<html>\n<head>\n<title>501 Not Implemented</title>\n</head>\n<body>\n<center><h1>501 Not Implemented</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"

#define ERROR_504 "<!DOCTYPE html>\n<html>\n<head>\n<title>504 Gateway timeout</title>\n</head>\n<body>\n<center><h1>504 Gateway timeout</h1></center>\n<hr><center>mginx</center>\n</body>\n</html>"



#define CREATED_201 \
"<!DOCTYPE html>" \
"<html lang=\"en\">" \
"<head>" \
"  <meta charset=\"UTF-8\">" \
"  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.1\">" \
"  <title>201 Created</title>" \
"  <style>" \
"    body { font-family: Arial, sans-serif; background-color: #f9f9f9; margin: 0; padding: 40px; }" \
"    .container { max-width: 600px; margin: auto; background: white; padding: 30px; border-radius: 8px; box-shadow: 0 2px 8px rgba(0,0,0,0.1); }" \
"    h1 { color: #28a745; }" \
"    p { font-size: 1.1em; color: #333; }" \
"    a { color: #007bff; text-decoration: none; }" \
"    a:hover { text-decoration: underline; }" \
"  </style>" \
"</head>" \
"<body>" \
"  <div class=\"container\">" \
"    <h1>Resource Created Successfully</h1>" \
"    <p>Your request has been processed successfully, and the new resource has been created.</p>" \
"    <p><a href=\"/\">Return to homepage</a></p>" \
"  </div>" \
"</body>" \
"</html>"


#define INDEX_MGINX "<!DOCTYPE html>\n<html>\n<head>\n<title>Welcome to mginx!</title>\n<style>body { width: 35em; margin: 0 auto; font-family: Tahoma, Verdana, Arial, sans-serif; background-color: #f8f8f8; color: #333; } h1 { color: #0f6cbf; }</style>\n</head>\n<body>\n<h1>Welcome to mginx!</h1>\n<p>If you see this page, the mginx web server is successfully working. Further configuration is required.</p>\n<p><em>Thank you for using mginx.</em></p>\n</body>\n</html>"

// std::string error_404 = "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n  <meta charset=\"UTF-8\">\n  <title>404 Not Found</title>\n  <style>\n    body {\n      font-family: Arial, sans-serif;\n      text-align: center;\n      padding: 50px;\n      background-color: #f2f2f2;\n    }\n    h1 {\n      font-size: 48px;\n      color: #333;\n    }\n    p {\n      font-size: 18px;\n      color: #666;\n    }\n  </style>\n</head>\n<body>\n  <h1>404</h1>\n  <p>Oops! The page you're looking for doesn't exist.</p>\n</body>\n</html>";

#endif
