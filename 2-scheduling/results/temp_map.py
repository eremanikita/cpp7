import matplotlib.pyplot as plt
import seaborn as sns
from pprint import pprint

data = [[0] * 20 for _ in range(10)]
with open("results_for_heatmap.log", 'r') as f:
    counter = 0
    for i in f.readlines():
        data[counter // 20][counter % 20] = float(i)
        counter += 1

pprint(data)
data.reverse()
h = sns.heatmap(data, xticklabels=[500 + 500 * x for x in range(20)],
                yticklabels=[2 + 2 * x for x in range(10)],
                cmap=sns.cm.rocket_r)
plt.xlabel('Tasks number')
plt.ylabel('Processors number')
plt.show()