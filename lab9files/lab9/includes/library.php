<?php

// Load user's private DB config
$direx = explode("/", getcwd());
define("DOCROOT", "/" . $direx[1] . "/" . $direx[2] . "/");

function connectDB() {
    $config = parse_ini_file(DOCROOT . "pwd/config.ini");

    $dsn = "mysql:host={$config['domain']};dbname={$config['dbname']};charset=utf8mb4";

    try {
        $pdo = new PDO(
            $dsn,
            $config["username"],
            $config["password"],
            [
                PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION,
                PDO::ATTR_DEFAULT_FETCH_MODE => PDO::FETCH_ASSOC,
                PDO::ATTR_EMULATE_PREPARES => false
            ]
        );
    } catch (PDOException $e) {
        die(json_encode(["error" => "Database connection failed"]));
    }

    return $pdo;
}
