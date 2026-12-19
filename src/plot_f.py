import matplotlib.pyplot as plt
import numpy as np

# data for the evolution of f (and c)
data = np.loadtxt("../run/output_f.dat")

i = []
f = []
c = []

# saving the values for i, f and c into their own lists
for item in data:
    i.append(item[0])
    f.append(item[1])
    c.append(item[2])

# plotting both into the same figure
fig, ax = plt.subplots()
ax2 = ax.twinx()

ax2.plot(i,c, color="k", alpha=0.5, label="temperature c")
ax.plot(i,f, label="footprint f")

ax2.set_ylabel("temperature c")
ax.set_ylabel("footprint f")
ax.set_xlabel("total iteration step i")
ax.legend() 
#ax2.legend() if I uncomment this, the labels are on top of 
# each other and I'm running out of time so there is now only label for f
plt.show()