<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.1">
    <title>404 Not Found</title>
    <style>
        body {
            font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
            background: #fafafa;
            color: #333;
            margin: 0;
            padding: 0;
            display: flex;
            justify-content: center;
            align-items: center;
            height: 100vh;
            text-align: center;
        }
        
        .container {
            max-width: 600px;
            padding: 2rem;
        }
        
        .error-code {
            font-size: 6rem;
            font-weight: 800;
            margin: 0;
            line-height: 1;
            color: #000;
            letter-spacing: -0.05em;
        }
        
        .error-message {
            font-size: 2rem;
            font-weight: 400;
            margin: 1rem 0 0;
            line-height: 1.3;
        }
        
        .error-description {
            font-size: 1.25rem;
            line-height: 1.6;
            color: #666;
            margin: 1.5rem auto;
            max-width: 30em;
        }
        
        @media (max-width: 600px) {
            .error-code {
                font-size: 4rem;
            }
            .error-message {
                font-size: 1.5rem;
            }
            .error-description {
                font-size: 1rem;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <h1 class="error-code">404</h1>
        <h2 class="error-message">Page not found</h2>
        <p class="error-description">We couldn't find the page you're looking for.</p>
    </div>
</body>
</html>