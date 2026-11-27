-- ATENCION: la primera linea borra la base si ya existe.
-- Si ya tenes datos cargados, sacala antes de ejecutar.
DROP DATABASE IF EXISTS asistencia;
CREATE DATABASE asistencia CHARACTER SET utf8mb4;
USE asistencia;

CREATE TABLE personas (
  dni VARCHAR(9) PRIMARY KEY,
  nombre VARCHAR(60),
  apellido VARCHAR(60),
  curso VARCHAR(20),
  huella_id TINYINT UNSIGNED UNIQUE
);

CREATE TABLE dispositivos (
  id INT AUTO_INCREMENT PRIMARY KEY,
  nombre VARCHAR(50) NOT NULL,
  ubicacion VARCHAR(100) NOT NULL
);

CREATE TABLE asistencias (
  id INT AUTO_INCREMENT PRIMARY KEY,
  dni VARCHAR(9) NOT NULL,
  dispositivo_id INT NOT NULL,
  fecha DATE NOT NULL,
  hora TIME NOT NULL,
  FOREIGN KEY (dni) REFERENCES personas(dni) ON UPDATE CASCADE,
  FOREIGN KEY (dispositivo_id) REFERENCES dispositivos(id),
  UNIQUE KEY uq_dni_fecha (dni, fecha)
);

INSERT INTO dispositivos (nombre, ubicacion) VALUES ('Sensor 1', 'Entrada principal');

-- Consulta para ver todas las asistencias:
-- SELECT p.dni, p.apellido, p.nombre, p.curso, d.ubicacion, a.fecha, a.hora
-- FROM asistencias a
-- JOIN personas p ON p.dni = a.dni
-- JOIN dispositivos d ON d.id = a.dispositivo_id
-- ORDER BY a.fecha DESC, a.hora DESC;
