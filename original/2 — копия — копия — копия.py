
import turtle

turtle.tracer(0, 0)

def hilbert(level, angle, step):
    if level == 0:
        return

    turtle.right(angle)
    hilbert(level - 1, -angle, step)

    turtle.forward(step)

    turtle.left(angle)
    hilbert(level - 1, angle, step)

    turtle.forward(step)

    hilbert(level - 1, angle, step)

    turtle.left(angle)
    turtle.forward(step)

    hilbert(level - 1, -angle, step)
    turtle.right(angle)


screen = turtle.Screen()
screen.setup(800, 800)
screen.bgcolor("white")

t = turtle.Turtle()
t.speed(0)
t.pensize(2)
t.color("blue")

# Начальные параметры
level = 4
step = 15
angle = 90

t.penup()
t.goto(-250, -250)
t.pendown()

hilbert(level, angle, step)

turtle.done()
