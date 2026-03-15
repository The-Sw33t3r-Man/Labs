<?php
// --- Step 1: Get username + password from POST (sticky username) ---
$username = $_POST['username'] ?? '';
$password = $_POST['password'] ?? '';

// --- Step 2: Declare errors array ---
$errors = [];

// --- Step 3: When the form is submitted ---
if (isset($_POST['submit'])) {

    // Include database connection
    require_once __DIR__ . '/includes/library.php';   // make sure db.php has your PDO code
    $pdo = getDB();          // your getDB() function from lab 3

    // --- Step 4: Prepare & run query to check username ---
    $stmt = $pdo->prepare("SELECT * FROM cois3430_lab_users WHERE username = ?");
    $stmt->execute([$username]);
    $user = $stmt->fetch();

    // --- Step 5: If username not found ---
    if (!$user) {
        $errors['invalid_username'] = true;
    } else {
        // --- Step 6: Username exists → verify password ---
        if (password_verify($password, $user['pwd'])) {

            // Start session and save user data
            session_start();
            $_SESSION['username'] = $user['username'];
            $_SESSION['userID']   = $user['userID'];

            // Redirect to address.php
            header("Location: address.php");
            exit;
        } else {
            // Password incorrect
            $errors['invalid_password'] = true;
        }
    }
}
?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>Login</title>
</head>
<body>

<h1>Login</h1>

<form method="post">

    <!-- Username field (sticky) -->
    <label>Username:</label>
    <input type="text" name="username" value="<?= htmlspecialchars($username) ?>">

    <?php if (isset($errors['invalid_username'])): ?>
        <p style="color:red;">Username does not exist.</p>
    <?php endif; ?>

    <br><br>

    <!-- Password field -->
    <label>Password:</label>
    <input type="password" name="password">

    <?php if (isset($errors['invalid_password'])): ?>
        <p style="color:red;">Incorrect password.</p>
    <?php endif; ?>

    <br><br>

    <button type="submit" name="submit">Login</button>
</form>

</body>
</html>
