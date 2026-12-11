-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: db
-- Gegenereerd op: 17 okt 2024 om 11:24
-- Serverversie: 10.6.19-MariaDB-ubu2004
-- PHP-versie: 8.2.24

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `iot_management`
--

-- --------------------------------------------------------

--
-- Tabelstructuur voor tabel `customers`
--

CREATE TABLE `customers` (
  `id` int(11) NOT NULL,
  `first_name` varchar(255) NOT NULL,
  `last_name` varchar(255) NOT NULL,
  `email` varchar(255) NOT NULL,
  `phone_number` varchar(255) NOT NULL,
  `address` varchar(255) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Gegevens worden geëxporteerd voor tabel `customers`
--

INSERT INTO `customers` (`id`, `first_name`, `last_name`, `email`, `phone_number`, `address`) VALUES
(1, 'Kurt', 'Van Der Steen', 'kurt.vandersteen@gmail.com', '0435984217', 'Leopoldstraat 11 2018 Antwerpen Belgie'),
(2, 'Ahmed', 'Abdullah', 'ahmed.abdullah@gmail.com', '0489652371', 'Leopoldstraat 19 2018 Antwerpen Belgie');

-- --------------------------------------------------------

--
-- Tabelstructuur voor tabel `devices`
--

CREATE TABLE `devices` (
  `id` int(11) NOT NULL,
  `device_type` varchar(255) NOT NULL,
  `serial_number` varchar(255) NOT NULL,
  `installation_date` date NOT NULL,
  `customer_id` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Gegevens worden geëxporteerd voor tabel `devices`
--

INSERT INTO `devices` (`id`, `device_type`, `serial_number`, `installation_date`, `customer_id`) VALUES
(1, 'Slimme thermostaat', 'ST-3921XKL-AB73', '2024-10-10', 1),
(2, 'Draadloos Router', 'WR-84T9D4C-F56Y', '2024-10-12', 1),
(3, 'Slimme Slot', 'BH-57J8Q2P-KC94', '2024-10-06', 2),
(4, 'Slimme Led Lamp', 'SLB-05R2A8X-WD33', '2024-10-01', 2),
(5, 'Slimme deurbel', 'DC-29H6Q3L-YV87', '2024-10-16', 1);

-- --------------------------------------------------------

--
-- Tabelstructuur voor tabel `maintenance_logs`
--

CREATE TABLE `maintenance_logs` (
  `id` int(11) NOT NULL,
  `device_id` int(11) NOT NULL,
  `technician_name` varchar(255) NOT NULL,
  `log_date` date NOT NULL,
  `notes` text NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Gegevens worden geëxporteerd voor tabel `maintenance_logs`
--

INSERT INTO `maintenance_logs` (`id`, `device_id`, `technician_name`, `log_date`, `notes`) VALUES
(1, 1, 'Frank Verhogen', '2024-10-17', 'Waardes geven goede resultaat.'),
(2, 2, 'Frank Verhogen', '2024-10-15', 'Router heeft goede beveiliging.'),
(3, 3, 'Thomas Meester', '2023-10-13', 'Slot is hersteld na foutmelding over detectie probleem.'),
(4, 4, 'Frank Verhogen', '2024-10-08', 'Led werkt op de app.'),
(5, 5, 'Thomas Meester', '2024-10-17', 'Camera gaf fout, kon geen foto trekken bij indrukken van bel.');

-- --------------------------------------------------------

--
-- Tabelstructuur voor tabel `sensors`
--

CREATE TABLE `sensors` (
  `id` int(11) NOT NULL,
  `sensor_type` varchar(255) NOT NULL,
  `device_id` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Gegevens worden geëxporteerd voor tabel `sensors`
--

INSERT INTO `sensors` (`id`, `sensor_type`, `device_id`) VALUES
(1, 'Temperatuur sensor', 1),
(2, 'Beweging sensor', 3),
(3, 'Lichtsensor', 4),
(4, 'Lucht sensor', 1),
(5, 'Camera', 5);

-- --------------------------------------------------------

--
-- Tabelstructuur voor tabel `sensor_readings`
--

CREATE TABLE `sensor_readings` (
  `id` int(11) NOT NULL,
  `sensor_id` int(11) NOT NULL,
  `reading_value` varchar(255) NOT NULL,
  `reading_timestamp` timestamp NOT NULL DEFAULT current_timestamp() ON UPDATE current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Gegevens worden geëxporteerd voor tabel `sensor_readings`
--

INSERT INTO `sensor_readings` (`id`, `sensor_id`, `reading_value`, `reading_timestamp`) VALUES
(1, 1, '32', '2024-10-17 09:20:49'),
(2, 3, 'Beweging', '2024-10-17 09:20:49'),
(3, 3, 'Geen beweging', '2024-10-17 10:13:11'),
(4, 1, '12', '2024-10-17 10:14:49'),
(5, 1, '45', '2024-10-17 10:14:54'),
(6, 1, '26', '2024-10-17 10:15:02'),
(7, 1, '7', '2024-10-17 10:15:25'),
(8, 1, '9', '2024-10-17 10:15:37'),
(9, 1, '15', '2024-10-17 10:44:32'),
(10, 1, '55', '2024-10-17 11:20:49'),
(11, 1, '15', '2024-10-17 11:23:14');

--
-- Indexen voor geëxporteerde tabellen
--

--
-- Indexen voor tabel `customers`
--
ALTER TABLE `customers`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `email` (`email`);

--
-- Indexen voor tabel `devices`
--
ALTER TABLE `devices`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `serial_number` (`serial_number`),
  ADD KEY `customers(customer_id)` (`customer_id`);

--
-- Indexen voor tabel `maintenance_logs`
--
ALTER TABLE `maintenance_logs`
  ADD PRIMARY KEY (`id`);

--
-- Indexen voor tabel `sensors`
--
ALTER TABLE `sensors`
  ADD PRIMARY KEY (`id`),
  ADD KEY `devices(device_id)` (`device_id`);

--
-- Indexen voor tabel `sensor_readings`
--
ALTER TABLE `sensor_readings`
  ADD PRIMARY KEY (`id`),
  ADD KEY `sensors(sensor_id)` (`sensor_id`);

--
-- AUTO_INCREMENT voor geëxporteerde tabellen
--

--
-- AUTO_INCREMENT voor een tabel `customers`
--
ALTER TABLE `customers`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=3;

--
-- AUTO_INCREMENT voor een tabel `devices`
--
ALTER TABLE `devices`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=6;

--
-- AUTO_INCREMENT voor een tabel `maintenance_logs`
--
ALTER TABLE `maintenance_logs`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=6;

--
-- AUTO_INCREMENT voor een tabel `sensors`
--
ALTER TABLE `sensors`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=6;

--
-- AUTO_INCREMENT voor een tabel `sensor_readings`
--
ALTER TABLE `sensor_readings`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=12;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
