# this is for plotting the initial and final positions of the rectangles

import numpy as np
import matplotlib.patches as mp
import matplotlib.pyplot as plt

# coordinates are all rows except the first
rectangles = np.loadtxt("../run/output_rects.dat",skiprows=1)

# the first is the size of the starting square
lims1 = np.loadtxt("../run/output_rects.dat", max_rows=1)
lims = lims1/1.8

# for plotting
artists = []
fig,axs = plt.subplots(1,2)
i = 0

# going through the rectangles
for rect in rectangles:
    # rectangles are saved as their own objects from matplotlib.patches
    artists.append(mp.Rectangle((rect[0],rect[1]),rect[2],-rect[3],color = f"C{i}"))
    # -rect[3] since I saved the upper left corner and python uses the lower left corner

    # first half into the first plot and second half into the second one
    if len(artists) < len(rectangles)//2+1:
        axs[0].add_artist(artists[-1])
    else:
        axs[1].add_artist(artists[-1])
    i += 1


# setting limits and drawing the plot
axs[0].set_xlim(-lims,lims)
axs[0].set_ylim(-lims,lims)
axs[1].set_xlim(-lims,lims)
axs[1].set_ylim(-lims,lims)
axs[0].set_title("initial position")
axs[1].set_title("final position")
plt.show()