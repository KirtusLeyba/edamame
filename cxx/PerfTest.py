import pyedamame as pye
import networkx as nx
import time
import matplotlib.pyplot as plt
import numpy as np

G = nx.erdos_renyi_graph(n = 1000, p = 0.0025)
TransformedG = nx.Graph()
for Node in G.nodes():
    TransformedG.add_node(str(Node))
for Edge in G.edges():
    TransformedG.add_edge(str(Edge[0]), str(Edge[1]))
G = TransformedG

Start = time.time()
PosPye = pye.SpringLayout(G, K=1.0/np.sqrt(len(G.nodes())), Friction=0.1, Steps=50, Equilibrium=10.0, Repulsion=200.0)
End = time.time()
Elapsed = End - Start
print(f"Edamame time: {Elapsed} seconds")

Start = time.time()
PosNX = nx.spring_layout(G)
End = time.time()
Elapsed = End - Start
print(f"NX time: {Elapsed} seconds")

Fig, Axes = plt.subplots(1, 2)
nx.draw_networkx(G, pos = PosPye, ax = Axes[0], node_size = 50, with_labels=False)
nx.draw_networkx(G, pos = PosNX, ax = Axes[1], node_size = 50, with_labels=False)
plt.tight_layout()
plt.savefig("./Local/Plots/Test.png", dpi = 200)
