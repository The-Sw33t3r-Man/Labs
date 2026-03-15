<?php
header("Content-Type: application/json; charset=UTF-8");
header("Access-Control-Allow-Origin: *");
header("Access-Control-Allow-Headers: Content-Type");
header("Access-Control-Allow-Methods: GET, POST, OPTIONS");

require_once("../includes/library.php");

$pdo = connectDB();

// Handle pre-flight OPTIONS request
if ($_SERVER["REQUEST_METHOD"] === "OPTIONS") {
    http_response_code(200);
    exit();
}

// ROUTING
$action = $_GET["action"] ?? null;

try {
    if ($action === "list") {
        // Return ALL contacts
        $stmt = $pdo->query("SELECT * FROM contacts");
        $results = $stmt->fetchAll();
        echo json_encode($results, JSON_PRETTY_PRINT);
        exit();
    }

    if ($action === "search") {
        $term = $_GET["term"] ?? "";
        $clean = "%$term%";
        $stmt = $pdo->prepare("SELECT * FROM contacts WHERE name LIKE ?");
        $stmt->execute([$clean]);
        echo json_encode($stmt->fetchAll(), JSON_PRETTY_PRINT);
        exit();
    }

    // If no valid action:
    echo json_encode(["error" => "Invalid API request"]);
}
catch (Exception $e) {
    echo json_encode(["error" => $e->getMessage()]);
}
