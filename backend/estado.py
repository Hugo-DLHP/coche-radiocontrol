"""Modelo: estado del coche y reglas de las órdenes.

Velocidad: 0-100 % (0% = PWM 70, el mínimo que mueve el motor; 100% = PWM 255). Dirección: -100 (izquierda) a 100 (derecha),
0 es el centro. Los botones izquierda/derecha/centro siguen valiendo y mueven
la dirección a los extremos o al centro.
"""

ORDENES = {"adelante", "atras", "parada", "izquierda", "derecha", "centro",
           "velocidad", "direccion"}


def _limitar(valor, minimo, maximo):
    return max(minimo, min(maximo, int(valor)))


class Coche:
    def __init__(self):
        self.movimiento = "parado"   # parado | adelante | atras
        self.velocidad = 10          # 0-100 %
        self.direccion_valor = 0     # -100 izquierda, 0 centro, 100 derecha

    @property
    def direccion(self):
        if self.direccion_valor < 0:
            return "izquierda"
        if self.direccion_valor > 0:
            return "derecha"
        return "centrada"

    def aplicar(self, orden: str, valor=None) -> dict:
        if orden not in ORDENES:
            return {"ok": False, "error": f"Orden no válida: {orden!r}"}
        if orden in ("adelante", "atras"):
            self.movimiento = orden
        elif orden == "parada":
            self.movimiento = "parado"
            self.direccion_valor = 0
        elif orden == "centro":
            self.direccion_valor = 0
        elif orden == "izquierda":
            self.direccion_valor = -100
        elif orden == "derecha":
            self.direccion_valor = 100
        elif orden == "velocidad":
            if valor is None:
                return {"ok": False, "error": "Falta el valor de velocidad"}
            self.velocidad = _limitar(valor, 0, 100)
        elif orden == "direccion":
            if valor is None:
                return {"ok": False, "error": "Falta el valor de dirección"}
            self.direccion_valor = _limitar(valor, -100, 100)
        return {"ok": True, **self.estado()}

    def estado(self) -> dict:
        return {"movimiento": self.movimiento, "direccion": self.direccion,
                "direccion_valor": self.direccion_valor,
                "velocidad": self.velocidad}
