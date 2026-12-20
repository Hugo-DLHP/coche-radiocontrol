// Botones, deslizadores y teclado hablan con el back-end Python:
// cada orden va a POST /api/orden y el estado pintado es el del servidor.
const texto = document.getElementById("estado");
const deslVelocidad = document.getElementById("velocidad");
let direccionValor = 0; // deslizador interno de dirección: -100..100
const valorVelocidad = document.getElementById("valor-velocidad");

function pintar(estado) {
  const mov = { parado: "Parado", adelante: "Avanzando", atras: "Retrocediendo" }[estado.movimiento];
  texto.textContent = `${mov} · Velocidad ${estado.velocidad}% · Dirección ${estado.direccion_valor}`;
  deslVelocidad.value = estado.velocidad;
  direccionValor = estado.direccion_valor;
  valorVelocidad.textContent = estado.velocidad + "%";
}

async function ordenar(orden, valor) {
  try {
    const respuesta = await fetch("/api/orden", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(valor === undefined ? { orden } : { orden, valor }),
    });
    const estado = await respuesta.json();
    if (estado.ok) pintar(estado);
    else texto.textContent = "Orden no válida";
  } catch {
    texto.textContent = "Sin conexión con el back-end";
  }
}

let espera = null;
function ordenarConEspera(orden, valor) {
  clearTimeout(espera);
  espera = setTimeout(() => ordenar(orden, valor), 60);
}
deslVelocidad.addEventListener("input", () => {
  valorVelocidad.textContent = deslVelocidad.value + "%";
  ordenarConEspera("velocidad", Number(deslVelocidad.value));
});

// Izquierda/derecha: mientras mantienes pulsado, el deslizador de dirección
// se mueve poco a poco hasta el límite; al soltar, se queda donde está.
let giro = null;
function empezarGiro(paso) {
  pararGiro();
  giro = setInterval(() => {
    const nuevo = Math.max(-100, Math.min(100, direccionValor + paso));
    direccionValor = nuevo;
    ordenar("direccion", nuevo);
    if (nuevo === -100 || nuevo === 100) pararGiro();
  }, 60);
}
function pararGiro() {
  if (giro) { clearInterval(giro); giro = null; }
}

document.querySelectorAll("button[data-orden]").forEach((b) => {
  const orden = b.dataset.orden;
  if (orden === "izquierda" || orden === "derecha") {
    const paso = orden === "izquierda" ? -4 : 4;
    b.addEventListener("pointerdown", (e) => { e.preventDefault(); empezarGiro(paso); });
    ["pointerup", "pointerleave", "pointercancel"].forEach((ev) =>
      b.addEventListener(ev, pararGiro));
  } else {
    b.addEventListener("click", () => ordenar(orden));
  }
});

document.addEventListener("keydown", (e) => {
  if (e.repeat) return;
  if (e.key === "ArrowUp") { e.preventDefault(); ordenar("adelante"); }
  else if (e.key === "ArrowDown") { e.preventDefault(); ordenar("atras"); }
  else if (e.key === "ArrowLeft") { e.preventDefault(); empezarGiro(-4); }
  else if (e.key === "ArrowRight") { e.preventDefault(); empezarGiro(4); }
  else if (e.key === " ") { e.preventDefault(); pararGiro(); ordenar("parada"); }
});
document.addEventListener("keyup", (e) => {
  if (e.key === "ArrowLeft" || e.key === "ArrowRight") pararGiro();
});

fetch("/api/estado").then((r) => r.json()).then(pintar).catch(() => {
  texto.textContent = "Sin conexión con el back-end";
});
