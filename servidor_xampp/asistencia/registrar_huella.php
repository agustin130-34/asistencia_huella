<?php
require 'config.php';

$huella = (int)($_POST['huella_id'] ?? 0);
$dni    = preg_replace('/\D/', '', $_POST['dni'] ?? '');

if ($huella < 1 || $huella > 127 || strlen($dni) < 7 || strlen($dni) > 9) {
  responder('ERR', 'Datos invalidos');
}

// Si ese ID de huella estaba asignado a otra persona, se lo saca
$pdo->prepare('UPDATE personas SET huella_id = NULL WHERE huella_id = ? AND dni <> ?')
    ->execute([$huella, $dni]);

// Crea la persona o le actualiza la huella
$pdo->prepare('INSERT INTO personas (dni, huella_id) VALUES (?, ?)
               ON DUPLICATE KEY UPDATE huella_id = VALUES(huella_id)')
    ->execute([$dni, $huella]);

responder('OK', "Huella $huella asignada al DNI $dni");
