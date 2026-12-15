"""
ПРОЦЕДУРА ШАГ(dx, dy)
    x := x + dx
    y := y + dy
    ЛИНИЯ(x, y)
КОНЕЦ ПРОЦЕДУРЫ


ПРОЦЕДУРА ВПРАВО(n)
    ЕСЛИ n > 0 ТО
        ВПРАВО(n - 1)
        ШАГ(h, h)
        ВНИЗ(n - 1)
        ШАГ(2 * h, 0)
        ВВЕРХ(n - 1)
        ШАГ(h, -h)
        ВПРАВО(n - 1)
    КОНЕЦ ЕСЛИ
КОНЕЦ ПРОЦЕДУРЫ


ПРОЦЕДУРА ВНИЗ(n)
    ЕСЛИ n > 0 ТО
        ВНИЗ(n - 1)
        ШАГ(-h, h)
        ВЛЕВО(n - 1)
        ШАГ(0, 2 * h)
        ВПРАВО(n - 1)
        ШАГ(h, h)
        ВНИЗ(n - 1)
    КОНЕЦ ЕСЛИ
КОНЕЦ ПРОЦЕДУРЫ


ПРОЦЕДУРА ВЛЕВО(n)
    ЕСЛИ n > 0 ТО
        ВЛЕВО(n - 1)
        ШАГ(-h, -h)
        ВВЕРХ(n - 1)
        ШАГ(-2 * h, 0)
        ВНИЗ(n - 1)
        ШАГ(-h, h)
        ВЛЕВО(n - 1)
    КОНЕЦ ЕСЛИ
КОНЕЦ ПРОЦЕДУРЫ


ПРОЦЕДУРА ВВЕРХ(n)
    ЕСЛИ n > 0 ТО
        ВВЕРХ(n - 1)
        ШАГ(h, -h)
        ВПРАВО(n - 1)
        ШАГ(0, -2 * h)
        ВЛЕВО(n - 1)
        ШАГ(-h, -h)
        ВВЕРХ(n - 1)
    КОНЕЦ ЕСЛИ
КОНЕЦ ПРОЦЕДУРЫ


НАЧАЛО
    ВВОД n, h

    x := 0
    y := 0

    ВПРАВО(n)
    ШАГ(h, h)

    ВНИЗ(n)
    ШАГ(-h, h)

    ВЛЕВО(n)
    ШАГ(-h, -h)

    ВВЕРХ(n)
    ШАГ(h, -h)
КОНЕЦ
"""



import turtle

n = int(input("Введите глубину рекурсии: "))
h = int(input("Введите длину шага: "))

x = 0
y = 0


def step(dx, dy):
    global x, y
    x += dx
    y += dy
    turtle.goto(x, -y)


def right(n):
    if n > 0:
        right(n - 1)
        step(h, h)
        down(n - 1)
        step(2 * h, 0)
        up(n - 1)
        step(h, -h)
        right(n - 1)


def down(n):
    if n > 0:
        down(n - 1)
        step(-h, h)
        left(n - 1)
        step(0, 2 * h)
        right(n - 1)
        step(h, h)
        down(n - 1)


def left(n):
    if n > 0:
        left(n - 1)
        step(-h, -h)
        up(n - 1)
        step(-2 * h, 0)
        down(n - 1)
        step(-h, h)
        left(n - 1)


def up(n):
    if n > 0:
        up(n - 1)
        step(h, -h)
        right(n - 1)
        step(0, -2 * h)
        left(n - 1)
        step(-h, -h)
        up(n - 1)


turtle.setup(1000, 1000)
turtle.speed(0)
turtle.tracer(0)
turtle.hideturtle()

x = -(2 ** (n + 1) - 1) * h
y = -(2 ** (n + 1) - 1) * h

turtle.penup()
turtle.goto(x, -y)
turtle.pendown()

right(n)
step(h, h)

down(n)
step(-h, h)

left(n)
step(-h, -h)

up(n)
step(h, -h)

turtle.update()
turtle.done()