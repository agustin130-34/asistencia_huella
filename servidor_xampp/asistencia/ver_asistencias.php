<?php
date_default_timezone_set('America/Argentina/Buenos_Aires');

$pdo = new PDO(
  'mysql:host=localhost;dbname=asistencia;charset=utf8mb4',
  'root', '',
  [PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION, PDO::ATTR_DEFAULT_FETCH_MODE => PDO::FETCH_ASSOC]
);

function e($s) { return htmlspecialchars($s ?? '', ENT_QUOTES, 'UTF-8'); }

// Filtros
$fecha  = $_GET['fecha'] ?? date('Y-m-d');
if (!preg_match('/^\d{4}-\d{2}-\d{2}$/', $fecha)) $fecha = date('Y-m-d');
$curso  = trim($_GET['curso'] ?? '');
$buscar = trim($_GET['buscar'] ?? '');

$cursos = $pdo->query("SELECT DISTINCT curso FROM personas
                       WHERE curso IS NOT NULL AND curso <> '' ORDER BY curso")
              ->fetchAll(PDO::FETCH_COLUMN);

// Filtros comunes (curso y búsqueda)
$extra = ''; $extraParams = [];
if ($curso !== '') { $extra .= ' AND p.curso = ?'; $extraParams[] = $curso; }
if ($buscar !== '') {
  $extra .= ' AND (p.dni LIKE ? OR p.nombre LIKE ? OR p.apellido LIKE ?)';
  $like = "%$buscar%";
  array_push($extraParams, $like, $like, $like);
}

// Presentes
$st = $pdo->prepare("SELECT p.dni, p.apellido, p.nombre, p.curso, d.ubicacion, a.hora
                     FROM asistencias a
                     JOIN personas p ON p.dni = a.dni
                     JOIN dispositivos d ON d.id = a.dispositivo_id
                     WHERE a.fecha = ? $extra
                     ORDER BY a.hora");
$st->execute(array_merge([$fecha], $extraParams));
$presentes = $st->fetchAll();

// Ausentes
$st = $pdo->prepare("SELECT p.dni, p.apellido, p.nombre, p.curso
                     FROM personas p
                     WHERE NOT EXISTS (SELECT 1 FROM asistencias a
                                       WHERE a.dni = p.dni AND a.fecha = ?) $extra
                     ORDER BY p.apellido, p.nombre");
$st->execute(array_merge([$fecha], $extraParams));
$ausentes = $st->fetchAll();

$esHoy = ($fecha === date('Y-m-d'));
?>
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<?php if ($esHoy): ?><meta http-equiv="refresh" content="30"><?php endif; ?>
<title>Asistencias</title>
<style>
  body { font-family: Arial, sans-serif; background: #f2f4f7; margin: 0; padding: 20px; color: #222; }
  .caja { max-width: 1000px; margin: 0 auto 20px; background: #fff; border-radius: 8px;
          padding: 20px; box-shadow: 0 1px 4px rgba(0,0,0,.1); }
  h1 { margin: 0 0 15px; font-size: 24px; }
  h2 { margin: 0 0 10px; font-size: 18px; }
  form { display: flex; flex-wrap: wrap; gap: 10px; align-items: end; }
  label { display: flex; flex-direction: column; font-size: 13px; gap: 4px; }
  input, select, button { padding: 7px 10px; border: 1px solid #ccc; border-radius: 5px; font-size: 14px; }
  button { background: #2563eb; color: #fff; border: none; cursor: pointer; }
  a.limpiar { font-size: 14px; color: #555; align-self: center; }
  .resumen { display: flex; gap: 15px; margin-top: 15px; }
  .tarjeta { flex: 1; padding: 12px; border-radius: 6px; text-align: center; font-size: 14px; }
  .tarjeta b { display: block; font-size: 26px; }
  .verde { background: #dcfce7; color: #166534; }
  .rojo  { background: #fee2e2; color: #991b1b; }
  table { width: 100%; border-collapse: collapse; font-size: 14px; }
  th, td { padding: 8px 10px; border-bottom: 1px solid #e5e7eb; text-align: left; }
  th { background: #f9fafb; }
  .vacio { color: #888; text-align: center; padding: 15px; }
  .tabla { overflow-x: auto; }
</style>
</head>
<body>

<div class="caja">
  <h1>Asistencias del <?= e(date('d/m/Y', strtotime($fecha))) ?></h1>

  <form method="get">
    <label>Fecha
      <input type="date" name="fecha" value="<?= e($fecha) ?>">
    </label>
    <label>Curso
      <select name="curso">
        <option value="">Todos</option>
        <?php foreach ($cursos as $c): ?>
          <option value="<?= e($c) ?>" <?= $c === $curso ? 'selected' : '' ?>><?= e($c) ?></option>
        <?php endforeach; ?>
      </select>
    </label>
    <label>Buscar (DNI, nombre o apellido)
      <input type="text" name="buscar" value="<?= e($buscar) ?>">
    </label>
    <button type="submit">Filtrar</button>
    <a class="limpiar" href="ver_asistencias.php">Limpiar</a>
  </form>

  <div class="resumen">
    <div class="tarjeta verde"><b><?= count($presentes) ?></b>Presentes</div>
    <div class="tarjeta rojo"><b><?= count($ausentes) ?></b>Ausentes</div>
  </div>
</div>

<div class="caja">
  <h2>Presentes</h2>
  <div class="tabla">
  <table>
    <tr><th>Hora</th><th>DNI</th><th>Apellido</th><th>Nombre</th><th>Curso</th><th>Lugar</th></tr>
    <?php if (!$presentes): ?>
      <tr><td colspan="6" class="vacio">No hay asistencias registradas</td></tr>
    <?php endif; ?>
    <?php foreach ($presentes as $r): ?>
      <tr>
        <td><?= e(substr($r['hora'], 0, 5)) ?></td>
        <td><?= e($r['dni']) ?></td>
        <td><?= e($r['apellido']) ?></td>
        <td><?= e($r['nombre']) ?></td>
        <td><?= e($r['curso']) ?></td>
        <td><?= e($r['ubicacion']) ?></td>
      </tr>
    <?php endforeach; ?>
  </table>
  </div>
</div>

<div class="caja">
  <h2>Ausentes</h2>
  <div class="tabla">
  <table>
    <tr><th>DNI</th><th>Apellido</th><th>Nombre</th><th>Curso</th></tr>
    <?php if (!$ausentes): ?>
      <tr><td colspan="4" class="vacio">No hay ausentes</td></tr>
    <?php endif; ?>
    <?php foreach ($ausentes as $r): ?>
      <tr>
        <td><?= e($r['dni']) ?></td>
        <td><?= e($r['apellido']) ?></td>
        <td><?= e($r['nombre']) ?></td>
        <td><?= e($r['curso']) ?></td>
      </tr>
    <?php endforeach; ?>
  </table>
  </div>
</div>

</body>
</html>
