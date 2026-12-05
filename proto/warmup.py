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
#print(np.shape(xv), np.shape(dy))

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
dP_x = np.stack([np.ones((N, N)), np.zeros((N, N)), np.multiply(np.cos(xv), np.cos(yv))], axis = -1) # shape (N, N, 2)

dP_y = np.stack([np.zeros((N, N)), np.ones((N, N)), np.multiply(np.sin(xv), -np.cos(yv))], axis = -1)

# The resulting gradient exact and approx as an array of shape (N, N, 2, 3)
# index 2 over (dP_x, dP_y) and index 3 over (x, y, z)
dP = np.stack([dP_x, dP_y], axis=-2)
#dP_ex = np.stack([dPx, dPy], axis=-2)
print(np.shape(dP))


# metric tensor
g = np.einsum('xyik,xyjk->xyij', dP, dP)
# means g[x, y, i, j] = \sum_{k = 0}^2 dP[x,y,i,k] * dP[x, y, j, k]
# so in position (x,y) we have a (2,2) matrix where each element is a dot product of dP_i \cdot dP_j

import scipy

K = 25

x_k, y_k = np.linspace(-1.5, 1.5, K), np.cos(np.linspace(-1.5, 1.5, K))


# flatten as a 1D array, only pass interior points so endpoints stay fixed
x0_in = np.concatenate((x_k[1:-1], y_k[1:-1]), axis = 0)

# function P(x,y) = (x,y, cos(x) * sin(y))
def P(u, v):
    return np.stack([u, v, np.multiply(np.cos(u), np.sin(v))], axis=-1)

# cost function whose input is 1D array
def E(params, fun, *args):
    # halve the params into two, -1 infers the length is K
    u_int, v_int = params.reshape(2, -1)
    u = np.concatenate([[x_k[0]], u_int, [x_k[-1]]])
    v = np.concatenate([[y_k[0]], v_int, [y_k[-1]]])
    points = fun(u, v)
    difference = np.diff(points, axis = 0)
    sq_norm_diff = np.square(np.linalg.norm(difference, axis=1))
    return float(np.sum(sq_norm_diff))


'''
I wish this was my code but I experimented with matplotlib animations with AI
'''
from matplotlib.animation import FuncAnimation

history = [x0_in.copy()]

def record_step(intermediate_result):
    history.append(intermediate_result.x.copy())

x_opt = scipy.optimize.minimize(E, x0_in, method="BFGS", args=P, callback = record_step)

line, = ax.plot([], [], [], color = "blue", linewidth = 2, zorder=10)

u_sol, v_sol = x_opt.x.reshape(2, -1)

def update(frame):
    u_sol, v_sol = history[frame].reshape(2, -1)
    # add the exterior points to the solution
    u_sol = np.concatenate([[x_k[0]], u_sol, [x_k[-1]]])
    v_sol = np.concatenate([[y_k[0]], v_sol, [y_k[-1]]])

    line.set_data(v_sol, u_sol)
    line.set_3d_properties(P(u_sol, v_sol)[:,2])
    ax.set_title(f"Iteration {frame} / {len(history)}")
    return line
# print the solution vs original
ax.plot(y_k, x_k, P(x_k, y_k)[:,2], color="red", linewidth=2, zorder=10)
print(u_sol, v_sol)
#ax.plot(v_sol, u_sol, P(u_sol, v_sol)[:,2], color="blue", linewidth=2, zorder=10)

#ax.plot()
ani = FuncAnimation(fig, update, frames=len(history), interval=50, blit=False, repeat=True)
#plt.title("A surface")
plt.show()
