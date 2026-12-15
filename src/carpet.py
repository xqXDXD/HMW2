import turtle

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
    if n == 0:
        square(x, y, h)
        return
    s = h / 3
    for i in range(3):
        for j in range(3):
            if i != 1 or j != 1:
                carpet(x + i*s, y + j*s, s, n - 1)

if __name__ == "__main__":
    n = int(input("Введите глубину: "))
    h = int(input("Введите длину стороны: "))
    if n < 0 or h <= 0:
        raise ValueError("Нужны n >= 0 и h > 0")
    turtle.setup(1000, 1000)
    turtle.tracer(0)
    turtle.hideturtle()
    carpet(-h/2, -h/2, h, n)
    turtle.update()
    turtle.done()
