<?php
// COIS-3430H — Lab 1
// Part 6: Your First Server-Side Rendered File
// Author: Sylvester Ezeh

// Step 1 — Declare string of character names
$names = "Harry Potter, Ron Weasley, Hermione Granger, Lavender Brown, Pavarti Patil, Neville Longbottom, Seamus Finnigan";

// Step 2 — Split string into array
$arrayNames = explode(", ", $names);

// Step 3 — Add an extra name
$arrayNames[] = "Draco Malfoy";

// Step 4 — Case-insensitive sort
natcasesort($arrayNames);

// Step 5 — Convert each name to Proper Title Case
$arrayNames = array_map('ucwords', $arrayNames);
?>
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Lab 1 | Character List</title>
  <link rel="stylesheet" href="css/style.css">
</head>
<body>
  <h1>Character List</h1>
  <ul>
    <?php foreach ($arrayNames as $name): ?>
      <?php 
        // Apply red if name contains 'h', blue otherwise
        $class = (stripos($name, 'h') !== false) ? 'red' : 'blue';
      ?>
      <li class="<?= $class ?>"><?= $name ?></li>
    <?php endforeach; ?>
  </ul>
</body>
</html>
