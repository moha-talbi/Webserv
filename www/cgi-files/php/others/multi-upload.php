<?php
if ($_SERVER['REQUEST_METHOD'] == "POST")
{
	$uploadDir = "uploads/"; // Make sure this folder is writable
	// Function to handle file upload
	function handleUpload($fieldName, $uploadDir) {
	    if (isset($_FILES[$fieldName]) && $_FILES[$fieldName]['error'] === UPLOAD_ERR_OK) {
		$filename = basename($_FILES[$fieldName]['name']);
		$tmpPath = $_FILES[$fieldName]['tmp_name'];
		$destination = $uploadDir . $filename;

		if (move_uploaded_file($tmpPath, $destination)) {
		    echo "Uploaded $fieldName as $filename<br>";
		} else {
		    echo "Failed to move $fieldName<br>";
		}
	    } else {
		echo "No file uploaded for $fieldName or error occurred.<br>";
	    }
	}

	// Create the upload directory if it doesn't exist
	if (!file_exists($uploadDir)) {
	    mkdir($uploadDir, 0777, true);
	}
	// Handle each file
	handleUpload('file1', $uploadDir);
	handleUpload('file2', $uploadDir);
	handleUpload('file3', $uploadDir);
	die();
}
?>
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>Upload 3 Files</title>
</head>
<body>
    <h2>Upload 3 Files</h2>
  <form action="/cgi-files/php/others/multi_upload.php" method="post" enctype="multipart/form-data">

        <label for="file1">File 1:</label>
        <input type="file" name="file1" id="file1"><br><br>

        <label for="file2">File 2:</label>
        <input type="file" name="file2" id="file2"><br><br>

        <label for="file3">File 3:</label>
        <input type="file" name="file3" id="file3"><br><br>

        <button type="submit">Upload Files</button>
    </form>
</body>
</html>