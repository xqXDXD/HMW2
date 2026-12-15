import turtle
screen = turtle.Screen()
t = turtle.Turtle()
t.speed(0)
def draw_koch(deg,t,length,depth):
    if depth == 0: 
        t.forward(length)
        return
    draw_koch(deg,t,length/3,depth-1)
    t.left(deg)
    draw_koch(deg,t,length/3,depth-1)
    t.right(2*deg)
    draw_koch(deg,t,length/3,depth-1)
    t.left(deg)
    draw_koch(deg,t,length/3,depth-1)

deg = float(input("Введите угол <=180: "))
for i in range (3):
    draw_koch(deg,t,300,3)
    t.right(120)
turtle.done()
