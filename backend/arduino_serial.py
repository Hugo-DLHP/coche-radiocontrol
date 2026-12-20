"""Puente entre Flask y el Arduino por el cable USB (puerto serie).

Busca el puerto del Arduino automáticamente. Si hay varios o no lo
encuentra, se puede fijar con la variable de entorno ARDUINO_PORT,
por ejemplo ARDUINO_PORT=COM5.
"""
import os
import threading

try:
    import serial
    from serial.tools import list_ports
except ImportError:  # pyserial no instalado todavía
    serial = None
    list_ports = None

_bloqueo = threading.Lock()
_conexion = None


def _buscar_puerto():
    puerto = os.environ.get("ARDUINO_PORT")
    if puerto:
        return puerto
    if list_ports is None:
        return None
    puertos = list(list_ports.comports())
    for p in puertos:
        texto = f"{p.description} {p.manufacturer or ''}".lower()
        if "arduino" in texto or "nano" in texto:
            return p.device
    return puertos[0].device if puertos else None


def enviar(orden: str, valor=None) -> dict:
    """Manda una orden de texto al Arduino. Devuelve si llegó o el error."""
    global _conexion
    if serial is None:
        return {"enviado": False, "error": "Falta pyserial: pip install -r requirements.txt"}
    with _bloqueo:
        try:
            if _conexion is None or not _conexion.is_open:
                puerto = _buscar_puerto()
                if not puerto:
                    return {"enviado": False, "error": "No se encontró el Arduino por USB"}
                _conexion = serial.Serial(puerto, 9600, timeout=1)
            if orden == "velocidad" and valor is not None:
                # La web manda 0-100 %; al Arduino va el PWM real (70-255).
                valor = round(70 + (255 - 70) * int(valor) / 100)
            texto = orden.upper() if valor is None else f"{orden.upper()} {int(valor)}"
            _conexion.write((texto + "\n").encode("utf-8"))
            return {"enviado": True, "puerto": _conexion.port}
        except Exception as exc:  # puerto ocupado, cable suelto, etc.
            _conexion = None
            return {"enviado": False, "error": str(exc)}
