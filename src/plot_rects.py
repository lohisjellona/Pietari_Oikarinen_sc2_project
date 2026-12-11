import numpy as np
import matplotlib.patches as mp
import matplotlib.pyplot as plt

rectangles = np.loadtxt("../run/output_rects.dat",skiprows=1)

lims1 = np.loadtxt("../run/output_rects.dat", max_rows=1)
lims = lims1/1.8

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



axs[0].set_xlim(-lims,lims)
axs[0].set_ylim(-lims,lims)
axs[1].set_xlim(-lims,lims)
axs[1].set_ylim(-lims,lims)
plt.show()