import pandas as pd
import matplotlib.pyplot as plt

# Leer CSV
df = pd.read_csv("threads_benchmark.csv")

threads = df["Threads"]
times = df["Total"]

# =========================================
# SPEEDUP
# =========================================

T1 = times.iloc[0]

speedup = T1 / times

# =========================================
# Gráfica Tiempo vs Threads
# =========================================

plt.figure(figsize=(8,5))

plt.plot(threads, times, marker='o')

plt.xlabel("Número de Hilos")
plt.ylabel("Tiempo Total (s)")
plt.title("Tiempo de Ejecución vs Número de Hilos")

plt.grid(True)

plt.savefig("execution_time.png", dpi=300)

plt.show()

# =========================================
# Gráfica Speedup vs Threads
# =========================================

plt.figure(figsize=(8,5))

plt.plot(threads, speedup, marker='o')

plt.xlabel("Número de Hilos")
plt.ylabel("Speedup")
plt.title("Aceleración (Speedup) vs Número de Hilos")

plt.grid(True)

plt.savefig("speedup.png", dpi=300)

plt.show()