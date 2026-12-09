import numpy as np
import matplotlib.patches as mp
import matplotlib.pyplot as plt

rectangles = np.loadtxt("../run/output.dat")

artists = []
fig,ax = plt.subplots()
i = 0

for rect in rectangles:
    artists.append(mp.Rectangle((rect[0],rect[1]),-rect[2],rect[3], fill=False,edgecolor=f"C{i}")) 
    #-rect[2] since I saved the upper left corner and python uses the lower left corner
    ax.add_artist(artists[-1])
    i += 1

ax.set_xlim(-10,10)
ax.set_ylim(-10,10)
plt.show()