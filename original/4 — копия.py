"""
ПРОЦЕДУРА ТРЕУГОЛЬНИК(A, B, C)
    ПЕРЕМЕСТИТЬСЯ(A.x, A.y)
    НАЧАТЬ ЗАЛИВКУ
    ЛИНИЯ(B.x, B.y)
    ЛИНИЯ(C.x, C.y)
    ЛИНИЯ(A.x, A.y)
    ЗАКОНЧИТЬ ЗАЛИВКУ
КОНЕЦ ПРОЦЕДУРЫ


ПРОЦЕДУРА САЛФЕТКА(A, B, C, n)
    ЕСЛИ n = 0 ТО
        ТРЕУГОЛЬНИК(A, B, C)
    ИНАЧЕ
        D.x := (A.x + B.x) / 2
        D.y := (A.y + B.y) / 2

        E.x := (B.x + C.x) / 2
        E.y := (B.y + C.y) / 2

        F.x := (A.x + C.x) / 2
        F.y := (A.y + C.y) / 2

        САЛФЕТКА(A, D, F, n - 1)
        САЛФЕТКА(D, B, E, n - 1)
        САЛФЕТКА(F, E, C, n - 1)
    КОНЕЦ ЕСЛИ
КОНЕЦ ПРОЦЕДУРЫ


НАЧАЛО
    ВВОД n, h

    A.x := 0
    A.y := 0

    B.x := h
    B.y := 0

    C.x := h / 2
    C.y := h * КОРЕНЬ(3) / 2

    САЛФЕТКА(A, B, C, n)
КОНЕЦ
"""

import turtle
import math

n = int(input("Введите глубину рекурсии: "))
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
    if n == 0:
        triangle(A, B, C)
    else:
        D = ((A[0] + B[0]) / 2,
             (A[1] + B[1]) / 2)

        E = ((B[0] + C[0]) / 2,
             (B[1] + C[1]) / 2)

        F = ((A[0] + C[0]) / 2,
             (A[1] + C[1]) / 2)

        sierpinski(A, D, F, n - 1)
        sierpinski(D, B, E, n - 1)
        sierpinski(F, E, C, n - 1)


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