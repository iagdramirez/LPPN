"""
Demostración del poder de Python en un solo script
- Concurrencia
- Análisis de datos
- Simulación de API
- Estadísticas
- Gráficos
- Automatización
"""

import random
import time
import threading
from statistics import mean
from collections import Counter
import matplotlib.pyplot as plt

# -----------------------------
# 1. Simulación de una API
# -----------------------------
def fake_api_call(user_id):
    time.sleep(random.uniform(0.2, 0.8))  # latencia simulada
    return {
        "user_id": user_id,
        "edad": random.randint(18, 60),
        "pais": random.choice(["SV", "GT", "HN", "CR"]),
        "score": random.randint(40, 100)
    }

# -----------------------------
# 2. Concurrencia (threads)
# -----------------------------
results = []

def worker(user_id):
    data = fake_api_call(user_id)
    results.append(data)

threads = []
start = time.time()

for i in range(1, 21):
    t = threading.Thread(target=worker, args=(i,))
    threads.append(t)
    t.start()

for t in threads:
    t.join()

print(f"✔ Datos obtenidos en {round(time.time() - start, 2)} segundos\n")

# -----------------------------
# 3. Análisis de datos
# -----------------------------
scores = [u["score"] for u in results]
paises = [u["pais"] for u in results]

print("📊 Estadísticas generales")
print(f"- Usuarios procesados: {len(results)}")
print(f"- Score promedio: {round(mean(scores), 2)}")
print(f"- Score máximo: {max(scores)}")
print(f"- Score mínimo: {min(scores)}\n")

# -----------------------------
# 4. Conteo y agregación
# -----------------------------
pais_count = Counter(paises)
print("🌎 Usuarios por país:")
for pais, total in pais_count.items():
    print(f"  {pais}: {total}")

# -----------------------------
# 5. Visualización
# -----------------------------
plt.figure()
plt.bar(pais_count.keys(), pais_count.values())
plt.title("Usuarios por país")
plt.xlabel("País")
plt.ylabel("Cantidad")
plt.tight_layout()
plt.show()

# -----------------------------
# 6. Automatización / decisión
# -----------------------------
print("\n🤖 Evaluación automática:")
for u in results:
    estado = "APROBADO" if u["score"] >= 70 else "RECHAZADO"
    print(f"Usuario {u['user_id']:02} | Score: {u['score']} | {estado}")

print("\n🚀 Demo completada con éxito")
