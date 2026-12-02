-- Smart Tool Management - MySQL schema
CREATE DATABASE IF NOT EXISTS smart_tool
  CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE smart_tool;

-- Access history (only accepted transactions are stored)
CREATE TABLE IF NOT EXISTS access_logs (
  id         INT UNSIGNED NOT NULL AUTO_INCREMENT,
  created_at TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP,
  name       VARCHAR(60)  NOT NULL,
  uid        VARCHAR(16)  NOT NULL,
  status     VARCHAR(20)  NOT NULL DEFAULT 'Diterima',
  PRIMARY KEY (id)
) ENGINE=InnoDB;

-- Current device state shown in the top card of the dashboard (always one row)
CREATE TABLE IF NOT EXISTS device_state (
  id        TINYINT UNSIGNED NOT NULL,
  status    VARCHAR(30) NOT NULL,
  user_name VARCHAR(60) NOT NULL DEFAULT '',
  uid       VARCHAR(16) NOT NULL DEFAULT '',
  servo     ENUM('LOCK','OPEN') NOT NULL DEFAULT 'LOCK',
  PRIMARY KEY (id)
) ENGINE=InnoDB;

INSERT IGNORE INTO device_state (id, status, user_name, uid, servo)
VALUES (1, 'Menunggu Kartu', '', '', 'LOCK');
