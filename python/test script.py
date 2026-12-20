import numpy as np

data = np.loadtxt("gyrologoffset.txt", dtype=float)

print("n =", len(data))
print("means:", data.mean(axis=0))
print("std:  ", data.std(axis=0))