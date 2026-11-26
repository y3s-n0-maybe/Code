import labplotlib as lp
import matplotlib.pyplot as plt
import pandas as pd

path = "C:\\Users\\Owner\\Desktop\\Code\\Second Year\\Labs\\Data\\"
ylab = ""
xlab = ""
file = ""

data = pd.read_csv(path + file)
lp.scatter_with_fit(data[xlab], data[ylab], 1, None, xlab, ylab, None, True)