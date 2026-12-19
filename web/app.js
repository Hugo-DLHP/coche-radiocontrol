// Estado simulado por ahora: en la fase 2 estas órdenes irán al back-end Python.
const estado = { movimiento: "parado", direccion: "centrada" };
const texto = document.getElementById("estado");
function pintar() {
  const mov = { parado: "Parado", adelante: "Avanzando", atras: "Retrocediendo" }[estado.movimiento];
  texto.textContent = `${mov} · Dirección ${estado.direccion}`;
}
function ordenar(orden) {
  if (orden === "adelante" || orden === "atras") estado.movimiento = orden;
  if (orden === "parada") { estado.movimiento = "parado"; estado.direccion = "centrada"; }
  if (orden === "izquierda" || orden === "derecha") estado.direccion = orden;
  pintar();
  console.log("Orden:", orden, estado);
}
document.querySelectorAll("button[data-orden]").forEach((b) => {
  b.addEventListener("click", () => ordenar(b.dataset.orden));
});
const teclas = { ArrowUp: "adelante", ArrowDown: "atras", ArrowLeft: "izquierda", ArrowRight: "derecha", " ": "parada" };
document.addEventListener("keydown", (e) => {
  const orden = teclas[e.key];
  if (orden) { e.preventDefault(); ordenar(orden); }
});
pintar();
