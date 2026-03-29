import matplotlib.pyplot as plt
import numpy as np
%matplotlib inline
x = np.random.rand(100) # 随机生成100个x坐标点
y = np.random.rand(100) # 随机生成100个y坐标点

plt.scatter(x, y) # 绘制散点
plt.show()