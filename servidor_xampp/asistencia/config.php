<?php
date_default_timezone_set('America/Argentina/Buenos_Aires');
define('API_KEY', 'epet34_clave');   // la misma que en el ESP32

$pdo = new PDO(
  'mysql:host=localhost;dbname=asistencia;charset=utf8mb4',
  'root', '',
  [PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION, PDO::ATTR_DEFAULT_FETCH_MODE => PDO::FETCH_ASSOC]
);

function responder($estado, $msg) {
  header('Content-Type: text/plain; charset=utf-8');
  echo "$estado;$msg";
  exit;
}

if (($_POST['key'] ?? '') !== API_KEY) responder('ERR', 'Clave invalida');
