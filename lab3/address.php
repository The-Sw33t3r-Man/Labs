<?php
require_once __DIR__ . "/includes/library.php";

function h($value)
{
  return htmlspecialchars($value ?? "", ENT_QUOTES, "UTF-8");
}

$search = trim($_GET['search'] ?? "");
$contacts = array();
$dbError = "";

try {
  $pdo = connectdb();
  $sql = "SELECT name, email, phoneType AS phone_type, phone, contactType AS contact_type 
        FROM cois3430_lab_contacts";

  $params = array();

  if ($search !== "") {
    $sql .= " WHERE name LIKE :search";
    $params[':search'] = "%" . $search . "%";
  }

  $sql .= " ORDER BY name ASC";

  $stmt = $pdo->prepare($sql);
  $stmt->execute($params);
  $contacts = $stmt->fetchAll();
} catch (PDOException $e) {
  $dbError = "We were unable to load the address book at this time.";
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
    <h1>My Address Book</h1>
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
      <h2>Entries</h2>
      <table id="results">
        <thead>
          <tr>
            <th>Name</th>
            <th>Email</th>
            <th>P. Type</th>
            <th>Phone Number</th>
            <th>Contact Type</th>
          </tr>
        </thead>
        <tbody>
          <?php if (!empty($dbError)) : ?>
            <tr>
              <td colspan="5"><?= h($dbError) ?></td>
            </tr>
          <?php elseif (empty($contacts)) : ?>
            <tr>
              <td colspan="5">No contacts matched your search.</td>
            </tr>
          <?php else : ?>
            <?php foreach ($contacts as $contact) : ?>
              <tr>
                <td><?= h($contact['name']) ?></td>
                <td><?= h($contact['email']) ?></td>
                <td><?= h($contact['phone_type']) ?></td>
                <td><?= h($contact['phone']) ?></td>
                <td><?= h($contact['contact_type']) ?></td>
              </tr>
            <?php endforeach; ?>
          <?php endif; ?>
        </tbody>
      </table>

    </div>
    <div id="right-side-container">
      <h2>Filter Results</h2>
      <form method="get">
        <label for="search">Name:</label>
        <input type="text" name="search" id="search" value="<?= h($search) ?>">
        <button type="submit">Filter Address Book</button>
      </form>
    </div>
  </main>
  <footer>&copy; COIS 3430, Inc. 2024 &mdash; Built by Sylvester Ezeh</footer>

</body>

</html>



