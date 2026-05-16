import pandas as pd
import matplotlib.pyplot as plt

# Leer CSV
df = pd.read_csv("histogram.csv")

# Crear figura
plt.figure(figsize=(12,6))

# Graficar canales
plt.plot(df["value"], df["R"], label="Red")
plt.plot(df["value"], df["G"], label="Green")
plt.plot(df["value"], df["B"], label="Blue")

# Configuración
plt.title("Histograma RGB")
plt.xlabel("Valor de intensidad")
plt.ylabel("Cantidad de píxeles")

plt.legend()

plt.grid(True)

# Guardar figura
plt.savefig("histogram.png", dpi=300)

# Mostrar
plt.show()
