import matplotlib.pyplot as plt
import pandas as pd

dir = "C:/Users/Owner/Desktop/Code/Second Year/Comp Phys/C++/Final Project/Plots/"

varray = ["Euler", "RK2", "RK4"]

steps = [1, 7, 30]
names = ["_Ang_Mom", "_Energy", "_Orbit"]

names_y = ["Angular Momentum (J s)", "Energy (J)", "x"]
names_x = ["Time (s)", "Time (s)", "y"]

print("Just Orbits?")
jo = input()
if jo == "n":
    for var in varray:
        data_dir = dir + "Data/" + var + "/"
        plot_dir = dir + "Images/" + var + "/"
        for step in steps:
            i = 0
            for name in names:
                filename = var + "_Step_" + str(step) 
                plot_fn = plot_dir + filename
                data_fn = data_dir + filename + name + ".csv"

                file = pd.read_csv(data_fn)

                if name == "_Orbit":
                    plt.figure(figsize = (8,8)) 
                    plt.plot(file[file.columns[0]], file[file.columns[1]], label = "Orbital Path")
                    plt.plot(0, 0, "o", color = "gold", markeredgecolor = "black", label = "Sun")
                    plt.ylabel("y position (m)")
                    plt.xlabel("x position (m)")
                    plt.legend(loc = 'upper right')
                    plt.savefig(plot_fn + "_Orbit.svg", format = 'svg')
                    plt.close()

                elif name == "_Ang_Mom":
                    fig, axs = plt.subplots(2, 1)
                    axs[0].plot(file[file.columns[0]], file[file.columns[1]])
                    axs[0].set_ylabel("Angular Momentum (J s)")

                elif name == "_Energy":
                    axs[1].plot(file[file.columns[0]], file[file.columns[1]])
                    axs[1].set_ylabel("Energy (J)")
                    axs[1].set_xlabel("Time (s)")
                    plt.tight_layout()
                    plt.savefig(plot_fn + "_Energy_Ang_Mom.svg", format = 'svg')
                    plt.close()

                i += 1

    jnames = ["_Ang_Mom", "_Energy"]
    planets = ["Earth", "Jupiter"]

    for planet in planets:
        for step in steps:
            i = 0
            for name in jnames:
                filename = planet + "_Step_" + str(step) 
                plot_fn = dir + "Images/Jupiter/" + filename
                data_fn = dir + "Data/Jupiter/" + filename + name + ".csv"

                file = pd.read_csv(data_fn)

                if name == "_Ang_Mom":
                    fig, axs = plt.subplots(2, 1)
                    axs[0].plot(file[file.columns[0]], file[file.columns[1]])
                    axs[0].set_title('Angular Momentum J(s)')

                elif name == "_Energy":
                    axs[1].plot(file[file.columns[0]], file[file.columns[1]])
                    axs[1].set_title('Energy (J)')
                    plt.tight_layout()
                    plt.savefig(plot_fn + "_Energy_Ang_Mom.svg", format = 'svg')
                    plt.close()

                i += 1

np = 1
pn = ["Mercury", "Venus", "Earth", "Mars", "Saturn", "Jupiter"]
d = 10

for step in steps:
    filename = "Orbit_Step_" + str(step) 
    plot_fn = dir + "Images/Jupiter/" + filename
    data_fn = dir + "Data/Jupiter/" + filename + ".csv"

    file = pd.read_csv(data_fn)

    plt.figure(figsize = (8,8)) 
    for i in range(0, np):
        plt.plot(file[file.columns[i]], file[file.columns[i+1]], label = "Orbital Path of " + pn[i])
    plt.plot(0, 0, "o", color = "gold", markeredgecolor = "black", label = "Sun")
    plt.xlim(d * -pow(10, 11), d * pow(10, 11))
    plt.ylim(d * -pow(10, 11), d * pow(10, 11))
    plt.ylabel("y position (m)")
    plt.xlabel("x position (m)")
    plt.legend(loc = 'upper right')
    plt.savefig(plot_fn + ".svg", format = 'svg')
    plt.close()






