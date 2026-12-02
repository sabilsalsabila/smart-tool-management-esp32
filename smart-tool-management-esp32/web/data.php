<?php
// JSON feed used by the dashboard for automatic refresh.
require __DIR__ . '/config.php';
header('Content-Type: application/json; charset=utf-8');

$pdo   = db();
$state = $pdo->query('SELECT status, user_name, uid, servo FROM device_state WHERE id=1')->fetch();
$logs  = $pdo->query(
    "SELECT DATE_FORMAT(created_at, '%H:%i:%s') AS waktu, name AS nama, uid, status
     FROM access_logs ORDER BY id DESC LIMIT 10"
)->fetchAll();

echo json_encode(['state' => $state, 'logs' => $logs]);
