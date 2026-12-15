import turtle
import math

n = int(input("Введите глубину: "))
h = int(input("Введите длину стороны: "))


def triangle(A, B, C):
    turtle.penup()
    turtle.goto(A)
    turtle.pendown()

    turtle.begin_fill()
    turtle.goto(B)
    turtle.goto(C)
    turtle.goto(A)
    turtle.end_fill()


def sierpinski(A, B, C, n):
    triangles = [(A, B, C)]

    for k in range(n):
        new_triangles = []

        for A, B, C in triangles:
            D = ((A[0] + B[0]) / 2,
                 (A[1] + B[1]) / 2)

            E = ((B[0] + C[0]) / 2,
                 (B[1] + C[1]) / 2)

            F = ((A[0] + C[0]) / 2,
                 (A[1] + C[1]) / 2)

            new_triangles.append((A, D, F))
            new_triangles.append((D, B, E))
            new_triangles.append((F, E, C))

        triangles = new_triangles

    for A, B, C in triangles:
        triangle(A, B, C)


turtle.setup(1000, 1000)
turtle.speed(0)
turtle.tracer(0)
turtle.hideturtle()

A = (-h / 2, -h * math.sqrt(3) / 4)
B = (h / 2, -h * math.sqrt(3) / 4)
C = (0, h * math.sqrt(3) / 4)

sierpinski(A, B, C, n)

turtle.update()
turtle.done()