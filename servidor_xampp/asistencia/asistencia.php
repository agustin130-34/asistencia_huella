<?php
require 'config.php';

$huella = (int)($_POST['huella_id'] ?? 0);
$disp   = (int)($_POST['dispositivo_id'] ?? 0);

$st = $pdo->prepare('SELECT dni, nombre, apellido FROM personas WHERE huella_id = ?');
$st->execute([$huella]);
$p = $st->fetch();
if (!$p) responder('ERR', 'Huella sin DNI');

$st = $pdo->prepare('SELECT id FROM dispositivos WHERE id = ?');
$st->execute([$disp]);
if (!$st->fetch()) responder('ERR', 'Dispositivo invalido');

$nombre = trim(($p['nombre'] ?? '') . ' ' . ($p['apellido'] ?? ''));
if ($nombre === '') $nombre = 'DNI ' . $p['dni'];

$fecha = date('Y-m-d');
$hora  = date('H:i:s');

$st = $pdo->prepare('SELECT id FROM asistencias WHERE dni = ? AND fecha = ?');
$st->execute([$p['dni'], $fecha]);
if ($st->fetch()) responder('DUP', $nombre);

$pdo->prepare('INSERT INTO asistencias (dni, dispositivo_id, fecha, hora) VALUES (?, ?, ?, ?)')
    ->execute([$p['dni'], $disp, $fecha, $hora]);

responder('OK', $nombre);
