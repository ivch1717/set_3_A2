import matplotlib.pyplot as plt
import pandas as pd
from matplotlib.ticker import MultipleLocator

df1 = pd.read_csv("output1.csv", header=None)
df2 = pd.read_csv("output2.csv", header=None)

x_major = MultipleLocator(8000)
y_major = MultipleLocator(1000)

X1 = df1.index * 100 + 500

plt.figure(figsize=(10,6))
plt.plot(X1, df1[0], label="Рандомный массив")
plt.plot(X1, df1[1], label="Отсортированный в обратном порядке")
plt.plot(X1, df1[2], label="Почти отсортированный")
plt.title("Чистый Merge Sort")
plt.xlabel("Размер массива")
plt.ylabel("Время в мкс")
plt.grid(); plt.legend()

plt.ylim(0, 33000)

plt.gca().xaxis.set_major_locator(x_major)
plt.gca().yaxis.set_major_locator(y_major)

X2 = df2.index * 100 + 500
plt.figure(figsize=(10,6))
plt.plot(X2, df2[6], label="Рандомный массив (limit=20)")
plt.plot(X2, df2[7], label="Отсортированный в обратном порядке (limit=20)")
plt.plot(X2, df2[8], label="Почти отсортированный (limit=20)")
plt.title("Merge+Insertion (limit=20)")
plt.xlabel("Размер массива")
plt.ylabel("Время в мкс")
plt.grid(); plt.legend()

plt.ylim(0, 25000)

plt.gca().xaxis.set_major_locator(x_major)
plt.gca().yaxis.set_major_locator(y_major)

plt.figure(figsize=(10,6))
limit_vals = [5,10,20,30,50]
cols_random = [0,3,6,9,12]
for idx, lim in zip(cols_random, limit_vals):
    plt.plot(X2, df2[idx], label=f"limit={lim}")
plt.title("Рандомный массив — все 5 limit")
plt.xlabel("Размер массива")
plt.ylabel("Время в мкс")
plt.grid(); plt.legend()

plt.ylim(0, 30000)

plt.gca().xaxis.set_major_locator(x_major)
plt.gca().yaxis.set_major_locator(y_major)

cols_reverse = [1,4,7,10,13]
plt.figure(figsize=(10,6))
for idx, lim in zip(cols_reverse, limit_vals):
    plt.plot(X2, df2[idx], label=f"limit={lim}")
plt.title("Отсортированный в обратном порядке — все 5 limit")
plt.xlabel("Размер массива")
plt.ylabel("Время в мкс")
plt.grid(); plt.legend()

plt.ylim(0, 20000)

plt.gca().xaxis.set_major_locator(x_major)
plt.gca().yaxis.set_major_locator(y_major)

cols_almost = [2,5,8,11,14]
plt.figure(figsize=(10,6))
for idx, lim in zip(cols_almost, limit_vals):
    plt.plot(X2, df2[idx], label=f"limit={lim}")
plt.title("Почти отсортированный — все 5 limit")
plt.xlabel("Размер массива")
plt.ylabel("Время в мкс")
plt.grid(); plt.legend()

plt.ylim(0, 30000)

plt.gca().xaxis.set_major_locator(x_major)
plt.gca().yaxis.set_major_locator(y_major)

plt.show()
