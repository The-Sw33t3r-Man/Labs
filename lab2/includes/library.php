<?php
// COIS-3430H – Lab 2
// Part 2 – Database Connection Function
// Author: Sylvester Ezeh

// Get the document and web root paths
$direx = explode("/", getcwd());
define('DOCROOT', '/' . $direx[1] . '/' . $direx[2] . '/');      // /home/username/
define('WEBROOT', '/' . $direx[1] . '/' . $direx[2] . '/' . $direx[3] . '/'); // /home/username/public_html/

function connectDB()
{
    // Load configuration
    $config = parse_ini_file(DOCROOT . 'pwd/config.ini');

    $dsn = "mysql:host={$config['domain']};dbname={$config['dbname']};charset=utf8mb4";

    $options = [
        PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION,
        PDO::ATTR_DEFAULT_FETCH_MODE => PDO::FETCH_ASSOC,
        PDO::ATTR_EMULATE_PREPARES   => false,
    ];

    try {
        $pdo = new PDO($dsn, $config['username'], $config['password'], $options);
    } catch (PDOException $e) {
        die(json_encode(["error" => "Database connection failed."]));
    }

    return $pdo;
}
?>
