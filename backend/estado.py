"""Modelo: estado del coche y reglas de las órdenes.

Todavía no toca hardware. En la fase 3, aplicar() enviará la orden al Arduino.
"""
ORDENES = {"adelante", "atras", "parada", "izquierda", "derecha", "centro"}

class Coche:
    def __init__(self):
        self.movimiento = "parado"
        self.direccion = "centrada"

    def aplicar(self, orden: str) -> dict:
        if orden not in ORDENES:
            return {"ok": False, "error": f"Orden no válida: {orden!r}"}
        if orden in ("adelante", "atras"):
            self.movimiento = orden
        elif orden == "parada":
            self.movimiento = "parado"
            self.direccion = "centrada"
        elif orden == "centro":
            self.direccion = "centrada"
        else:
            self.direccion = orden
        return {"ok": True, **self.estado()}

    def estado(self) -> dict:
        return {"movimiento": self.movimiento, "direccion": self.direccion}
