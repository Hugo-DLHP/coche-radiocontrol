// Los botones ya hablan con el back-end Python: cada orden va a POST /api/orden
// y el estado que se pinta es el que devuelve el servidor, no uno simulado.
const texto = document.getElementById("estado");

function pintar(estado) {
  const mov = { parado: "Parado", adelante: "Avanzando", atras: "Retrocediendo" }[estado.movimiento];
  texto.textContent = `${mov} · Dirección ${estado.direccion}`;
}

async function ordenar(orden) {
  try {
    const respuesta = await fetch("/api/orden", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ orden }),
    });
    const estado = await respuesta.json();
    if (estado.ok) pintar(estado);
    else texto.textContent = "Orden no válida";
  } catch {
    texto.textContent = "Sin conexión con el back-end";
  }
}

document.querySelectorAll("button[data-orden]").forEach((b) => {
  b.addEventListener("click", () => ordenar(b.dataset.orden));
});

const teclas = { ArrowUp: "adelante", ArrowDown: "atras", ArrowLeft: "izquierda", ArrowRight: "derecha", " ": "parada" };
document.addEventListener("keydown", (e) => {
  const orden = teclas[e.key];
  if (orden) { e.preventDefault(); ordenar(orden); }
});

// Al cargar, pedimos el estado actual al servidor.
fetch("/api/estado").then((r) => r.json()).then(pintar).catch(() => {
  texto.textContent = "Sin conexión con el back-end";
});
