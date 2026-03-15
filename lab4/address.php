<?php
// -------------------------------
// PART 3 — Session Authentication
// -------------------------------
session_start();

// If user is NOT logged in → redirect to login.php
if (!isset($_SESSION['username'])) {
    header("Location: login.php");
    exit;
}

// -----------------------------
// Connect to database
// -----------------------------
require_once './includes/library.php';
$pdo = connectDB();

// Get logged-in user ID from session
$userID = $_SESSION['userID'];

// Get search value from URL
$search = $_GET['search'] ?? "";

// --------------------------------------
// PART 3 — User-Specific Select Queries
// --------------------------------------
if (!empty($search)) {

    // Prepared statement with user filter + search text
    $sql = "SELECT
                `name`,
                `email`,
                `phoneType`,
                `phone`,
                `contactType`
            FROM `cois3430_lab_contacts`
            WHERE `userID` = ?
            AND `name` LIKE ?";

    $contacts = $pdo->prepare($sql);
    $contacts->execute([$userID, "%$search%"]);

} else {

    // Only show the logged-in user's entries
    $sql = "SELECT
                `name`,
                `email`,
                `phoneType`,
                `phone`,
                `contactType`
            FROM `cois3430_lab_contacts`
            WHERE `userID` = ?";

    $contacts = $pdo->prepare($sql);
    $contacts->execute([$userID]);
}
?>
<!DOCTYPE html>
<html lang="en">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Address Book</title>
    <link rel="stylesheet" href="./styles/main.css">
</head>

<body>
    <header>
        <h1>My Address Book</hh1>
    </header>
    <main>
        <nav>
            <h2>Menu</h2>
            <ul>
                <li><a href="#">Home</a></li>
                <li><a href="contact.php">Add Contact</a></li>
                <li><a href="address.php">View Address Book</a></li>
            </ul>
        </nav>

        <div id="center-container">
            <!-- Lab 4: Show logged-in user's username -->
            <h2><?= htmlspecialchars($_SESSION['username']) ?>'s Entries</h2>

            <table id="results">
                <thead>
                    <th>Name</th>
                    <th>Email</th>
                    <th>P. Type</th>
                    <th>Phone Number</th>
                    <th>Contact Type</th>
                </thead>
                <tbody>
                    <?php foreach ($contacts as $contact) : ?>
                        <tr>
                            <td><?= htmlspecialchars($contact['name']) ?></td>
                            <td><?= htmlspecialchars($contact['email']) ?></td>
                            <td><?= htmlspecialchars($contact['phoneType']) ?></td>
                            <td><?= htmlspecialchars($contact['phone']) ?></td>
                            <td><?= htmlspecialchars($contact['contactType']) ?></td>
                        </tr>
                    <?php endforeach; ?>
                </tbody>
            </table>
        </div>

        <div id="right-side-container">
            <h2>Filter Results</h2>
            <form method="get">
                <label for="search">Name:</label>
                <input type="text" name="search" id="search" value="<?= htmlspecialchars($search) ?>">
                <button type="submit">Filter Address Book</button>
            </form>
        </div>
    </main>

    <footer>&copy; COIS 3430, Inc. 2024 — Built by {{ name }}</footer>
</body>

</html>
