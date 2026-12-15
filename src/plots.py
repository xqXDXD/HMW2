from pathlib import Path
import math, runpy, csv, sys
from unittest.mock import patch
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.collections import LineCollection, PolyCollection
import numpy as np

root = Path(__file__).resolve().parents[1]
out = root / 'results'
out.mkdir(exist_ok=True)
blue = '#174a78'
names = ['Линейное', 'Квадратичное', 'Псевдослучайное', 'Двойное',
         'Упоряд. квадратичное', 'Упоряд. двойное']
colors = ['#154b88','#e07814','#10877b','#993665','#583baf','#282d32']
with open(out/'measurements.csv') as f:
    data = list(csv.DictReader(f))

def save(fig, name):
    fig.savefig(out/(name+'.png'), dpi=210, bbox_inches='tight', pad_inches=0.12)
    plt.close(fig)

def chart(group, field, name):
    fig, ax = plt.subplots(figsize=(9,4.7))
    labels = names if group=='open' else ['Обычные цепочки','Отсортированные цепочки']
    for i, label in enumerate(labels):
        a = [r for r in data if r['type']==group and int(r['method'])==i]
        x = [int(r['n']) for r in a]
        y = [float(r[field]) for r in a]
        ax.plot(x,y,marker='os^Dvx'[i],color=colors[i],label=label,
                linestyle=['-','-','--',':','-.','--'][i],linewidth=2,markersize=7)
    ax.set_xticks(x)
    ax.set_xlabel('Количество ключей')
    ax.set_ylabel('Среднее число проверок')
    ax.grid(alpha=.22)
    ax.spines[['top','right']].set_visible(False)
    ax.legend(frameon=False,ncol=2,loc='upper left',fontsize=9)
    ax.set_ylim(0, max(l.get_ydata().max() for l in ax.lines)*1.25)
    save(fig,name)

class Pen:
    def __init__(self):
        self.x=self.y=self.angle=0
        self.down=True
        self.lines=[]
        self.polys=[]
    def Screen(self): return self
    def Turtle(self): return self
    def left(self,a): self.angle+=a
    def right(self,a): self.angle-=a
    def forward(self,h):
        a=math.radians(self.angle)
        self.goto(self.x+h*math.cos(a), self.y+h*math.sin(a))
    def goto(self,x,y=None):
        if y is None: x,y=x
        if self.down: self.lines.append(((self.x,self.y),(x,y)))
        self.x,self.y=x,y
    def penup(self): self.down=False
    def pendown(self): self.down=True
    def begin_fill(self): self.start=len(self.lines)
    def end_fill(self): self.polys.append([a for a,b in self.lines[self.start:]])
    def noop(self,*args): pass
    setup=speed=tracer=hideturtle=update=done=mainloop=bgcolor=pensize=color=noop

def draw(pattern,*args):
    file=next((root/'original').glob(pattern)) if pattern else root/'src/carpet.py'
    pen=Pen()
    with patch.dict(sys.modules,{'turtle':pen}),patch('builtins.input',side_effect=args):
        runpy.run_path(str(file),run_name='__main__')
    return pen

def panel(name, items):
    fig,axes=plt.subplots(1,len(items),figsize=(4*len(items),4.3),squeeze=False)
    for ax,(p,label) in zip(axes[0],items):
        if p.polys: ax.add_collection(PolyCollection(p.polys,color=blue,linewidth=.15))
        else: ax.add_collection(LineCollection(p.lines,colors=blue,linewidth=1.15))
        ax.autoscale()
        ax.set_aspect('equal')
        ax.axis('off')
        ax.set_title(label,fontsize=14)
    fig.tight_layout()
    save(fig,name)

for group in ('chain','open'):
    for field in ('hit','miss'): chart(group,field,group+'_'+field)

snow=[]
for angle in (45,60,90):
    a=draw('1.py',angle)
    b=draw('1.iter*',angle,3)
    assert np.allclose(a.lines,b.lines) and len(a.lines)==192
    snow.append((a,f'Угол {angle}°'))
panel('koch',snow)
a,b=draw('2 —*'),draw('2.iter*')
assert len(a.lines)==len(b.lines)==255
assert np.allclose((np.array(a.lines)-a.lines[0][0])/15,np.array(b.lines)*[1,-1]/18.75)
panel('hilbert',[(a,'Рекурсия'),(b,'Итерация')])
curves=[]
for i in [1,2,3,4]:
    a=draw('3 —*',i,6)
    assert len(a.lines)==4**(i+1) and a.lines[0][0]==a.lines[-1][1]
    curves.append((a,'n = '+str(i)))
panel('curve',curves)
for name,rec,it,base,levels in [('triangle','4 —*','4.iter*',3,[1,3,6]),
                                ('carpet',None,'4.2*',8,[1,2,4])]:
    items=[]
    for n in range(levels[-1]+1):
        a,b=draw(rec,n,600),draw(it,n,600)
        assert len(a.polys)==base**n and np.allclose(a.polys,b.polys)
        if n in levels: items.append((a,'n = '+str(n)))
    panel(name,items)
print('OK')
