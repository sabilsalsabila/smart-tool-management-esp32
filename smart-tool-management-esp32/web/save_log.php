<?php
// Receives data from the ESP32 (HTTP POST) and stores it in MySQL.
require __DIR__ . '/config.php';
header('Content-Type: text/plain; charset=utf-8');

if ($_SERVER['REQUEST_METHOD'] !== 'POST') { http_response_code(405); exit('Method not allowed'); }

$status = mb_substr(trim($_POST['status'] ?? ''), 0, 30);
$name   = mb_substr(trim($_POST['name']   ?? ''), 0, 60);
$uid    = strtoupper(mb_substr(trim($_POST['uid'] ?? ''), 0, 16));
$servo  = strtoupper(trim($_POST['servo'] ?? ''));
$log    = ($_POST['log'] ?? '0') === '1';

if ($status === '' || !in_array($servo, ['LOCK', 'OPEN'], true)) {
    http_response_code(400); exit('Bad request');
}

$pdo = db();
$pdo->prepare('UPDATE device_state SET status=:s, user_name=:n, uid=:u, servo=:v WHERE id=1')
    ->execute([':s' => $status, ':n' => $name, ':u' => $uid, ':v' => $servo]);

if ($log && $name !== '' && $uid !== '') {
    $pdo->prepare("INSERT INTO access_logs (name, uid, status) VALUES (:n, :u, 'Diterima')")
        ->execute([':n' => $name, ':u' => $uid]);
}
echo 'OK';
