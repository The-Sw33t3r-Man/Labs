<?php
require_once __DIR__ . "/includes/library.php";

function h($value)
{
  return htmlspecialchars($value ?? "", ENT_QUOTES, "UTF-8");
}

$validPhoneTypes = ["Mobile", "Home", "Work"];
$validContactTypes = ["friend", "family", "coworker", "other"];

$name = trim($_POST['name'] ?? "");
$email = trim($_POST['email'] ?? "");
$phoneType = $_POST['phone-type'] ?? "";
$area = trim($_POST['area-code'] ?? "");
$phone = trim($_POST['phone'] ?? "");
$ext = trim($_POST['ext'] ?? "");
$contactType = $_POST['contact-type'] ?? array();

if (!in_array($phoneType, $validPhoneTypes, true)) {
  $phoneType = "";
}

if (!is_array($contactType)) {
  $contactType = array();
}
$contactType = array_values(array_intersect($validContactTypes, $contactType));

$errors = array();
$dbError = "";

if (isset($_POST['submit'])) {

  if ($name === "") {
    $errors['name'] = true;
  }

  if (empty(filter_var($email, FILTER_VALIDATE_EMAIL))) {
    $errors['email'] = true;
  }

  $formattedPhone = "";
  if ($area !== "" && $phone !== "") {
    $formattedPhone = "(" . $area . ") " . $phone;
  }

  if ($formattedPhone !== "" && $ext !== "") {
    $formattedPhone .= ", " . $ext;
  }

  $contactTypes = join(", ", $contactType);

  if (empty($errors)) {
    try {
      $pdo = connectdb();
      $query = "INSERT INTO contacts (name, email, phone_type, phone, contact_type)
                VALUES (:name, :email, :phone_type, :phone, :contact_type)";
      $stmt = $pdo->prepare($query);
      $stmt->execute([
        ":name" => $name,
        ":email" => $email,
        ":phone_type" => $phoneType,
        ":phone" => $formattedPhone,
        ":contact_type" => $contactTypes
      ]);

      header("Location:address.php");
      exit();
    } catch (PDOException $e) {
      $dbError = "We were unable to save this contact. Please try again later.";
    }
  }
}
?>

<!DOCTYPE html>
<html lang="en">

<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Add Contacts</title>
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
      <h2>Add Contact Entry</h2>
      <form method="post" novalidate>
        <?php if (!empty($dbError)) : ?>
          <p class="error"><?= h($dbError) ?></p>
        <?php endif; ?>
        <div class="form-item col">
          <label for="name">Name</label>
          <input id="name" type="name" name="name" placeholder="Tom Jones" aria-required value="<?= h($name) ?>" />
          <span class="error <?= !isset($errors['name']) ? 'hidden' : '' ?>">
            You must enter a name.
          </span>
        </div>
        <div class="form-item col">
          <label for="email">Email Address</label>
          <input id="email" type="email" name="email" placeholder="tom@nookinc.com" value="<?= h($email) ?>" />
          <span class="error <?= !isset($errors['email']) ? 'hidden' : '' ?>">
            You must enter an email.
          </span>
        </div>
        <fieldset>
          <legend>Phone Number</legend>
          <div class="form-row">
            <div class="form-item col">
              <label for="phone-type" sr-only>Number Type</label>
              <select name="phone-type" id="phone-type">
                <option value="">Type</option>
                <option value="Mobile" <?= $phoneType === "Mobile" ? "selected" : "" ?>>Mobile</option>
                <option value="Home" <?= $phoneType === "Home" ? "selected" : "" ?>>Home</option>
                <option value="Work" <?= $phoneType === "Work" ? "selected" : "" ?>>Work</option>
              </select>
            </div>
            <div class="form-item col">
              <label for="area-code">Area Code</label>
              <input id="area-code" type="area-code" name="area-code" size="3" maxlength="3" placeholder="705" value="<?= h($area) ?>" />
            </div>
            <div class="form-item col">
              <label for="phone">Phone</label>
              <input id="phone" type="phone" name="phone" size="8" maxlength="8" placeholder="748-1011" value="<?= h($phone) ?>" />
            </div>
            <div class="form-item col">
              <label for="ext">Ext</label>
              <input id="ext" type="ext" name="ext" size="4" maxlength="10" placeholder="1559" value="<?= h($ext) ?>" />
            </div>
          </div>
        </fieldset>
        <fieldset>
          <legend>Contact Type</legend>
          <div class="form-item row">
            <input type="checkbox" name="contact-type[]" id="friend" value="friend" <?= in_array("friend", $contactType) ? "checked" : "" ?> />
            <label for="friend">Friend</label>
          </div>
          <div class="form-item row">
            <input type="checkbox" name="contact-type[]" id="family" value="family" <?= in_array("family", $contactType) ? "checked" : "" ?> />
            <label for="family">Family</label>
          </div>
          <div class="form-item row">
            <input type="checkbox" name="contact-type[]" id="coworker" value="coworker" <?= in_array("coworker", $contactType) ? "checked" : "" ?> />
            <label for="coworker">Co-worker</label>
          </div>
          <div class="form-item row">
            <input type="checkbox" name="contact-type[]" id="other" value="other" <?= in_array("other", $contactType) ? "checked" : "" ?> />
            <label for="other">Other</label>
          </div>
        </fieldset>
        <div>
          <button id="submit" type="submit" name="submit">Submit</button>
        </div>
      </form>
    </div>
    <div id="right-side-container"></div>
  </main>

  <footer>&copy; COIS 3430, Inc. 2024 &mdash; Built by Sylvester Ezeh</footer>


</body>

</html>
