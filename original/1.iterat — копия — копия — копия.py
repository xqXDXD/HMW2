import turtle
screen = turtle.Screen()
t = turtle.Turtle()
t.speed(10)
angle=float(input("ugol:" ))
depth = int(input("Введите глубину: "))
commands= "F"
for i in range(depth):
    new_commande =""
    for char in commands:
        if char =="F":
            new_commande+= "F+F--F+F"
        else:
            new_commande+= char
    commands = new_commande

segment_length = 300/(3**depth)
for i in range(3):
    for char in commands:
        if char =="F":
            t.forward(segment_length)
        elif char =="+":
            t.left(angle)
        elif char == "-":
            t.right(angle)
    t.right(120)
screen.mainloop()
turtle.done
