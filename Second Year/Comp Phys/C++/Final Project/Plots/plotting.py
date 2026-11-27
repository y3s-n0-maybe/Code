import matplotlib.pyplot as plt
import pandas as pd

varray = ["Euler", "RK2", "RK4"]

steps = [1, 7, 30]
names = ["_Ang_Mom", "_Energy", "_Orbit"]

names_y = ["Angular Momentum (J s)", "Energy (J)", "x"]
names_x = ["Time (s)", "Time (s)", "y"]

for var in varray:
    dir = "Second Year/Comp Phys/C++/Final Project/Plots/" + var + "/"
    for step in steps:
        i = 0
        for name in names:
            filename = var + "_Step_" + str(step) 
            img_dir = dir + "Images/" + filename
            plt_fn = dir + filename + name 

            file = pd.read_csv(plt_fn)

            if name == "_Orbit":
                plt.figure(figsize = (8,8)) 
                plt.plot(file[file.columns[0]], file[file.columns[1]], label = "Orbital Path")
                plt.plot(0, 0, "o", color = "gold", markeredgecolor = "black", label = "Sun")
                plt.ylabel("y position (m)")
                plt.xlabel("x position (m)")
                plt.legend(loc = 'upper right')
                plt.savefig(img_dir + "_Orbit.svg", format = 'svg')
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
                plt.savefig(img_dir + "_Energy_Ang_Mom.svg", format = 'svg')
                plt.close()

            i += 1

jnames = ["_Ang_Mom", "_Energy"]
planets = ["Earth", "Jupiter"]

dir = "Second Year/Comp Phys/C++/Final Project/Plots/Jupiter/"
for planet in planets:
    for step in steps:
        i = 0
        for name in jnames:
            filename = planet + "_Step_" + str(step) 
            img_dir = dir + "Images/" + filename
            plt_fn = dir + filename + name 

            file = pd.read_csv(plt_fn)

            if name == "_Ang_Mom":
                fig, axs = plt.subplots(2, 1)
                axs[0].plot(file[file.columns[0]], file[file.columns[1]])
                axs[0].set_title('Angular Momentum J(s)')

            elif name == "_Energy":
                axs[1].plot(file[file.columns[0]], file[file.columns[1]])
                axs[1].set_title('Energy (J)')
                plt.tight_layout()
                plt.savefig(img_dir + "_Energy_Ang_Mom.svg", format = 'svg')
                plt.close()

            i += 1

dir = "Second Year/Comp Phys/C++/Final Project/Plots/Jupiter/"
for step in steps:
    filename = "Orbit_Step_" + str(step) 
    img_dir = dir + "Images/" + filename
    plt_fn = dir + filename 

    file = pd.read_csv(plt_fn)

    plt.figure(figsize = (8,8)) 
    plt.plot(file[file.columns[0]], file[file.columns[1]], label = "Orbital Path of Earth")
    plt.plot(file[file.columns[2]], file[file.columns[3]], label = "Orbital Path of Jupiter")
    plt.plot(0, 0, "o", color = "gold", markeredgecolor = "black", label = "Sun")
    plt.ylabel("y position (m)")
    plt.xlabel("x position (m)")
    plt.legend(loc = 'upper right')
    plt.savefig(img_dir + ".svg", format = 'svg')
    plt.close()






