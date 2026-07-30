<?php
// Setting a cookie
// setcookie(name, value, expire, path, domain, secure, httponly);
setcookie("username", "JohnDoe", time() + (86400 * 30), "/"); // 86400 = 1 day

// Reading a cookie
if(isset($_COOKIE["username"])) {
    echo "Welcome back, " . $_COOKIE["username"];
} else {
    echo "Hello, new visitor!";
}

// Deleting a cookie (set expiration time in the past)
if(isset($_COOKIE["username"])) {
    setcookie("username", "", time() - 3600, "/");
    echo "<br>Cookie 'username' is deleted.";
}
?>

