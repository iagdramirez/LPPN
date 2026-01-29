/**
 * Demostración del poder de JavaScript (Node.js)
 * - Concurrencia async
 * - Simulación de API
 * - Procesamiento de datos
 * - Estadísticas
 * - Automatización
 */

const { performance } = require("perf_hooks");

// -----------------------------
// 1. Simulación de API async
// -----------------------------
function fakeApiCall(userId) {
  return new Promise((resolve) => {
    const delay = Math.random() * 600 + 200;

    setTimeout(() => {
      resolve({
        userId,
        edad: Math.floor(Math.random() * 43) + 18,
        pais: ["SV", "GT", "HN", "CR"][Math.floor(Math.random() * 4)],
        score: Math.floor(Math.random() * 61) + 40
      });
    }, delay);
  });
}

// -----------------------------
// 2. Concurrencia (Promise.all)
// -----------------------------
async function main() {
  console.log("🚀 Demo de poder en JavaScript (Node.js)\n");

  const start = performance.now();

  const requests = [];
  for (let i = 1; i <= 20; i++) {
    requests.push(fakeApiCall(i));
  }

  const results = await Promise.all(requests);

  const end = performance.now();
  console.log(`✔ Datos obtenidos en ${((end - start) / 1000).toFixed(2)} segundos\n`);

  // -----------------------------
  // 3. Análisis de datos
  // -----------------------------
  const scores = results.map(u => u.score);
  const promedio = scores.reduce((a, b) => a + b, 0) / scores.length;

  console.log("📊 Estadísticas generales");
  console.log(`- Usuarios procesados: ${results.length}`);
  console.log(`- Score promedio: ${promedio.toFixed(2)}`);
  console.log(`- Score máximo: ${Math.max(...scores)}`);
  console.log(`- Score mínimo: ${Math.min(...scores)}\n`);

  // -----------------------------
  // 4. Agrupación por país
  // -----------------------------
  const paisCount = {};
  for (const u of results) {
    paisCount[u.pais] = (paisCount[u.pais] || 0) + 1;
  }

  console.log("🌎 Usuarios por país:");
  for (const [pais, total] of Object.entries(paisCount)) {
    console.log(`  ${pais}: ${total}`);
  }

  // -----------------------------
  // 5. Lógica de negocio
  // -----------------------------
  console.log("\n🤖 Evaluación automática:");
  for (const u of results) {
    const estado = u.score >= 70 ? "APROBADO" : "RECHAZADO";
    console.log(
      `Usuario ${String(u.userId).padStart(2, "0")} | Score: ${u.score} | ${estado}`
    );
  }

  console.log("\n⚡ Demo completada con éxito");
}

main().catch(console.error);
