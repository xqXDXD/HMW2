import turtle

n = int(input("Введите глубину: "))
h = int(input("Введите длину стороны: "))


def square(x, y, h):
    turtle.penup()
    turtle.goto(x, y)
    turtle.pendown()

    turtle.begin_fill()
    turtle.goto(x + h, y)
    turtle.goto(x + h, y + h)
    turtle.goto(x, y + h)
    turtle.goto(x, y)
    turtle.end_fill()


def carpet(x, y, h, n):
    squares = [(x, y, h)]

    for k in range(n):
        new_squares = []

        for x, y, h in squares:
            s = h / 3

            for i in range(3):
                for j in range(3):
                    if i != 1 or j != 1:
                        newX = x + i * s
                        newY = y + j * s

                        new_squares.append((newX, newY, s))

        squares = new_squares

    for x, y, h in squares:
        square(x, y, h)


turtle.setup(1000, 1000)
turtle.speed(0)
turtle.tracer(0)
turtle.hideturtle()

x = -h / 2
y = -h / 2

carpet(x, y, h, n)

turtle.update()
turtle.done()