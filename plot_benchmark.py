import pandas as pd
import matplotlib.pyplot as plt

# Datos
data = {
    "Scheduler": [
        "static",
        "dynamic", "dynamic", "dynamic", "dynamic", "dynamic", "dynamic",
        "guided", "guided", "guided", "guided", "guided", "guided"
    ],
    "Chunk": [
        "default",
        1, 4, 8, 16, 32, 64,
        1, 4, 8, 16, 32, 64
    ],
    "Tiempo": [
        18.053,
        20.887, 16.122, 18.783, 15.782, 16.516, 14.554,
        17.302, 17.874, 18.021, 16.252, 17.382, 17.892
    ]
}

# Crear DataFrame
df = pd.DataFrame(data)

# Etiquetas para el eje X
df["Etiqueta"] = df["Scheduler"] + "-" + df["Chunk"].astype(str)

# Ordenar de menor a mayor por tiempo
df = df.sort_values(by="Tiempo")

# Crear gráfica
plt.figure(figsize=(12, 6))
plt.bar(df["Etiqueta"], df["Tiempo"])

# Personalización
plt.xlabel("Scheduler - Chunk")
plt.ylabel("Tiempo (s)")
plt.title("Comparación de tiempos")
plt.xticks(rotation=45)

# Mostrar
plt.tight_layout()
plt.show()
plt.savefig("benchmark.png", dpi=300)