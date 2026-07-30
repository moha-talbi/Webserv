#!/bin/bash

# HTML content
echo "<html>"
echo "<head><title>CGI Shell Script Example</title></head>"
echo "<body>"
echo "<h1>Hello, World!</h1>"
echo "<p>This page was build uisng bash scripting.</p>"

# Get environment variables from the CGI request
echo "<p>Request Method: $REQUEST_METHOD</p>"

# Display the current date and time
echo "<p>Current date and time: $(date)</p>"

# Display a message if a parameter was passed in the URL (optional)
if [ -n "$QUERY_STRING" ]; then
    echo "<p>You passed the following parameter: $QUERY_STRING</p>"
else
    echo "<p>No parameters were passed.</p>"
fi

echo "</body>"
echo "</html>"

