import numpy as np
import matplotlib.patches as mp
import matplotlib.pyplot as plt

rectangles = np.loadtxt("../run/output.dat")


artists = []
fig,axs = plt.subplots(1,2)
i = 0

for rect in rectangles:
    artists.append(mp.Rectangle((rect[0],rect[1]),rect[2],-rect[3], fill=False,edgecolor=f"C{i}")) 
    #-rect[3] since I saved the upper left corner and python uses the lower left corner
    if len(artists) < len(rectangles)//2+1:
        axs[0].add_artist(artists[-1])
    else:
        axs[1].add_artist(artists[-1])
    i += 1



axs[0].set_xlim(-10,10)
axs[0].set_ylim(-10,10)
axs[1].set_xlim(-10,10)
axs[1].set_ylim(-10,10)
plt.show()