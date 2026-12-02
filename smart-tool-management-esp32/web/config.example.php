<?php
// Copy this file to config.php and fill in your values. Do NOT upload config.php.
const DB_HOST = 'localhost';
const DB_NAME = 'smart_tool';
const DB_USER = 'root';
const DB_PASS = 'YOUR_DB_PASSWORD';

date_default_timezone_set('Asia/Jakarta');

function db(): PDO {
    static $pdo = null;
    if ($pdo === null) {
        $pdo = new PDO(
            'mysql:host=' . DB_HOST . ';dbname=' . DB_NAME . ';charset=utf8mb4',
            DB_USER, DB_PASS,
            [PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION,
             PDO::ATTR_DEFAULT_FETCH_MODE => PDO::FETCH_ASSOC]
        );
        $pdo->exec("SET time_zone = '+07:00'");
    }
    return $pdo;
}
