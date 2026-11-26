import labplotlib as lp
import matplotlib.pyplot as plt
import pandas as pd
path = "C:\\Users\\Owner\\Desktop\\Code\\Second Year\\Labs\\Data\\"

data = pd.read_csv(path + "lab1-inertia.csv")
lp.scatter_with_fit(data["Distance"], data["Time ^ 2"])
plt.show()