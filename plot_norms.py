import numpy as np
import matplotlib.pyplot as plt

# Load data
data = np.loadtxt('matrix_norms.txt')

fig, ax = plt.subplots(figsize=(6, 5))

# Plot heatmap using jet colormap
im = ax.imshow(data, cmap='jet', interpolation='nearest')

# Add colorbar
cbar = plt.colorbar(im, ax=ax, fraction=0.046, pad=0.04)

# Plot white dashed line on the diagonal
#ax.plot([0, data.shape[1]-1], [0, data.shape[0]-1], color='white', linestyle='--', linewidth=1.5)

# Text box in top right
min_val = np.min(data)
avg_val = np.mean(data)
max_val = np.max(data)
textstr = f'Min:{min_val:.0f}\nAvg:{avg_val:.0f}\nMax:{max_val:.0f}'
props = dict(boxstyle='square,pad=0.3', facecolor='white', alpha=1.0, edgecolor='none')
ax.text(0.95, 0.95, textstr, transform=ax.transAxes, fontsize=10,
        verticalalignment='top', horizontalalignment='right', bbox=props)

# Remove ticks
ax.set_xticks([])
ax.set_yticks([])

plt.tight_layout()
plt.savefig('matrix_norms.png', dpi=300, bbox_inches='tight')
print("Rank 0: Successfully generated matrix_norms.png via Python")
