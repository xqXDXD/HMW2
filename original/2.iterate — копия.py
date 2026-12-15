import turtle

screen = turtle.Screen()
t = turtle.Turtle()
t.speed(0)
turtle.tracer(0)

depth = 4
commands ="A"
for _ in range(depth):
    new_commande =""
    for char in commands:
        if char =="A":
            new_commande+="+BF-AFA-FB+"
        elif char == "B":
            new_commande+="-AF+BFB+FA-"
        else:
            new_commande+=char
        commands = new_commande
length=300/(2**depth)
for char in commands:
    if char =="F":
        t.forward(length)
    elif char =="+":
        t.left(90)
    elif char =="-":
        t.right(90)
turtle.done()