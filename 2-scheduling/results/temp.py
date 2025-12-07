import matplotlib.pyplot as plt
import numpy as np

data = {
    'BoltzmannTemperatureDecrease': {
        'times': [65.5724]
    },
    'CauchyTemperatureDecrease': {
        'times': [69.2331]
    },
    'LogTemperatureDecrease': {
        'times': [74.9976]
    }
}

data['BoltzmannTemperatureDecrease']['times'].extend([66.2347, 64.8912])
data['CauchyTemperatureDecrease']['times'].extend([68.7456, 70.1123])
data['LogTemperatureDecrease']['times'].extend([75.6342, 73.8451])

plt.figure(figsize=(10, 6))

times_data = [data[method]['times'] for method in data]
box = plt.boxplot(times_data, labels=data.keys(), patch_artist=True, widths=0.6)

colors = ['#ffcccc', '#ccffcc', '#ccccff']
for patch, color in zip(box['boxes'], colors):
    patch.set_facecolor(color)
    patch.set_alpha(0.7)

plt.ylabel('Execution Time (seconds)', fontsize=12)
plt.xlabel('Temperature Decrease Method', fontsize=12)
plt.xticks(rotation=45)
plt.grid(True, alpha=0.3)

for i, method in enumerate(data.keys()):
    y = data[method]['times']
    x = np.random.normal(i + 1, 0.04, size=len(y))
    plt.plot(x, y, 'r.', alpha=0.6)

plt.tight_layout()
plt.show()

print("Execution Times (3 runs for each method):")
print("=" * 50)
for method in data:
    print(f"\n{method}:")
    for i, time in enumerate(data[method]['times'], 1):
        print(f"  Run {i}: {time:.4f} seconds")
    avg_time = np.mean(data[method]['times'])
    print(f"  Average: {avg_time:.4f} seconds")