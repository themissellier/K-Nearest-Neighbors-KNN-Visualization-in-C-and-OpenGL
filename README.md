## 🎯 K-Nearest Neighbors (KNN) Visualization in C

This project is an interactive visualization of the K-Nearest Neighbors algorithm (KNN) implemented in C using OpenGL (GLFW).
It displays randomly placed crosses on a 2D plane, and when the user clicks anywhere, the program highlights and connects the K nearest crosses to the clicked position.

## 🧩 Overview

The program demonstrates how KNN works geometrically:

Each cross represents a data point.

Clicking on the window marks a query point (the mouse position).

The program calculates distances to all other crosses and identifies the K closest ones.

These nearest neighbors are highlighted in orange, connected to the query point, and enclosed in a circle representing the search radius.

## 🧠 Features

🖱️ Interactive mouse input – click anywhere to select a point.

🔍 Scroll to change K – increase or decrease the number of nearest neighbors dynamically.

🎨 Real-time OpenGL rendering of crosses, connections, and circle radius.

⚡ Efficient computation of Euclidean distances and dynamic sorting.

🪶 Simple, clear implementation in pure C with GLFW.

🧰 Technologies

C / OpenGL (GLFW3)

Euclidean Distance for nearest neighbor computation

Interactive visualization in a real-time graphics window

## ⚙️ How It Works

Random Generation – nb_cross white crosses are placed randomly on the screen.

Mouse Click – records the clicked position as the query point.

Distance Calculation – computes the distance from each cross to the query point.

Sorting – sorts all crosses by proximity.

Visualization – highlights and connects the K nearest crosses in orange, draws a circle encompassing them.

Scroll Wheel – dynamically changes the value of K (the number of neighbors).

## 🕹️ Controls

🖱️ Left Click:	Select a query point

🔁 Mouse Scroll:	Increase / decrease the number of neighbors (K)

🔲 Resize Window:	Automatically adjusts OpenGL viewport

❌ ESC / Close:	Exit program

## 📸 Example

<img src="KNN.jpg" alt="KNN Example" width="45%">

## 🧮 Core Functions

drawCross():	Draws a white cross at a position

randomCross():	Randomly generates positions for all crosses

distance_point_mouse():	Computes distance between a point and the mouse

sort_positions_distance():	Sorts all crosses by distance to the mouse

drawCrossInCircle():	Highlights the K nearest crosses in orange

drawLinesCross():	Draws orange lines connecting nearest neighbors

drawCircle():	Draws the boundary circle around the Kth nearest cross

#
Here you can find more of my projects : https://github.com/themissellier/My-projects
