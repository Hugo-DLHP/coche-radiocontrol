"""Back-end mínimo con Flask.

Equivalencia con el MVC del TFG en PHP:
- Rutas Flask  = controladores (reciben la petición y deciden).
- web/         = vista (HTML/CSS/JS que ve el usuario).
- estado.py    = modelo (estado del coche y, más adelante, la base de datos).
"""
from flask import Flask, jsonify, request, send_from_directory
from pathlib import Path
from estado import Coche

app = Flask(__name__)
coche = Coche()
WEB = Path(__file__).resolve().parent.parent / "web"

@app.get("/")
def inicio():
    return send_from_directory(WEB, "index.html")

@app.get("/<path:archivo>")
def estaticos(archivo):
    return send_from_directory(WEB, archivo)

@app.post("/api/orden")
def orden():
    datos = request.get_json(silent=True) or {}
    resultado = coche.aplicar(datos.get("orden", ""))
    return jsonify(resultado), (200 if resultado["ok"] else 400)

@app.get("/api/estado")
def estado():
    return jsonify(coche.estado())

if __name__ == "__main__":
    app.run(host="127.0.0.1", port=5000, debug=True)
