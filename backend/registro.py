"""Registro de órdenes en SQLite.

Cada orden válida que llega al back-end se guarda con su hora y el estado
resultante. Es la parte de datos del modelo: app.py decide, estado.py
mantiene el coche y este módulo guarda el historial.
"""
import sqlite3
from datetime import datetime
from pathlib import Path

RUTA_BD = Path(__file__).resolve().parent / "coche.db"


def _conexion():
    conexion = sqlite3.connect(RUTA_BD)
    conexion.execute(
        """
        CREATE TABLE IF NOT EXISTS ordenes (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            momento TEXT NOT NULL,
            orden TEXT NOT NULL,
            movimiento TEXT NOT NULL,
            direccion TEXT NOT NULL
        )
        """
    )
    return conexion


def guardar(orden, estado):
    with _conexion() as conexion:
        conexion.execute(
            "INSERT INTO ordenes (momento, orden, movimiento, direccion) VALUES (?, ?, ?, ?)",
            (datetime.now().isoformat(timespec="seconds"), orden, estado["movimiento"], estado["direccion"]),
        )


def ultimas(limite=20):
    with _conexion() as conexion:
        filas = conexion.execute(
            "SELECT momento, orden, movimiento, direccion FROM ordenes ORDER BY id DESC LIMIT ?",
            (limite,),
        ).fetchall()
    return [
        {"momento": m, "orden": o, "movimiento": mv, "direccion": d}
        for m, o, mv, d in filas
    ]
