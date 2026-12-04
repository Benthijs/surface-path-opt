''' 
In this file I used AI to give me warmup exercises. The troubleshooting
was done by me and the classes looked up in the documentation. 
'''

import numpy as np

# Numpy Warmup: Grid and Surface Evaluation
# Build a grid for (u, v) \in [-2, 2]^2
N = 50
x = np.linspace(-2., 2., num = N)
y = x

xv, yv = np.meshgrid(x, y, indexing = "ij")
dx = x[1] - x[0]
dy = dx
print(np.shape(xv), np.shape(dy))

# f(x, y) = sin(x) * cos(x)
zv = np.multiply(np.sin(xv), np.cos(yv))

# plot the surface
import matplotlib.pyplot as plt
fig, ax = plt.subplots(subplot_kw ={"projection": "3d"})
ax.plot_surface(xv, yv, zv, vmin = zv.min() * 2 , cmap= "Blues")
ax.set_xlabel('x')
ax.set_ylabel('y')
ax.set_zlabel('z')

# Graph of surface as array of shape (N, N, 3)
P = np.stack([xv, yv, zv], axis = -1)

# compute the gradient along x (axis 0) and v (axis 1)
# spacing dx and dy specified for correct gradient scale
#dP_x, dP_y = np.gradient(P, dx, dy, axis=(0,1), edge_order = 2)
# the numpy gradient function uses second order difference 
# f(x_{i+1}) - f(x_{i-1})  / 2h + \mathcal{O}(h^2)
# when the data is evenly spaced! Otherwise see notes in documentation
# Setting edge order to two we use second order difference at edges as well
# using a 3-point forward difference formula

# or just evaluate the gradient directly
dP_x = np.multiply(np.cos(xv), np.cos(yv))
dP_y = np.multiply(np.sin(xv), -np.cos(yv))

# The resulting gradient exact and approx as an array of shape (N, N, 2, 3)
# index 2 over (dP_x, dP_y) and index 3 over (x, y, z)
dP = np.stack([dP_x, dP_y], axis=-2)
#dP_ex = np.stack([dPx, dPy], axis=-2)


# metric tensor
g = np.einsum('xyik,xyjk->xyij', dP, dP)
# means g[x, y, i, j] = \sum_{k = 0}^2 dP[x,y,i,k] * dP[x, y, j, k]
# so in position (x,y) we have a (2,2) matrix where each element is a dot product of dP_i \cdot dP_j

import scipy

K = 25

x_k, y_k = np.linspace(-1.5, 1,5, K), np.linspace(-1.5, 1.5, K)

# flatten as a 1D array
x0 = np.concatenate((x_k, y_k), axis = 0)

# cost function whose input is 1D array
def E(x, *args):
    return np.sum([])

x_opt = scipy.optimize.minimize(E, x0, method="BFGS")

#ax.plot()
plt.title("A surface")
plt.show()
