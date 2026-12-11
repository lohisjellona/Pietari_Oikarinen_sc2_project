import matplotlib.pyplot as plt
import numpy as np

data = np.loadtxt("../run/output_f.dat")

i = []
f = []
c = []

for item in data:
    i.append(item[0])
    f.append(item[1])
    c.append(item[2])

fig, ax = plt.subplots()
ax2 = ax.twinx()

ax.set_yscale("log")
ax2.set_yscale("log")
ax.plot(i,f)
ax2.plot(i,c)
ax2.set_ylabel("temperature c")
ax.set_ylabel("footprint f")
ax.set_xlabel("iteration step i")
plt.show()