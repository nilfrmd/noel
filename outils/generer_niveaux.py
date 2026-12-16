# Génère niveau.cpp : niveaux 1-3 écrits à la main, 4-20 tirés au hasard (graine fixe) puis vérifiés.
import random, sys
from collections import deque
W, H, TR = 15, 10, (0, 9)
rnd = random.Random(2026)

MANUELS = {
 1: dict(duree=180, carte=[
    "...............","...C.......C...",".....C.........","...............","...............",
    "....C.....C..C.","...............","..C.........C..","......C........","..............."],
    lutins=[(1,3,13,3),(8,0,8,9)],
    com=["Niveau 1 = le jeu du cahier des charges : 9 cadeaux, 2 lutins, pas de sapin, pas de bonus."]),
 2: dict(duree=150, carte=[
    "..S..........C.",".C.S......S....",".....C....S.C..","...............","...SS.C....SS..",
    ".C....K.....C..","...............","..S..C...S...H.","....S.....C..S.","......C........"],
    lutins=[(1,3,13,3),(8,0,8,9),(12,6,2,6)], com=["Niveau 2 : 10 cadeaux, 3 lutins, des sapins, une grande hotte et un cookie."]),
 3: dict(duree=180, carte=[
    ".C..S...K.S..C.","...S..C.C...S..",".S.C......S..C.","...............","C.S.....S...S..",
    "...C..S.C....C.",".S........S...H","...............","..C.S...S.C.S..","..............."],
    lutins=[(1,3,13,3),(13,7,1,7),(5,0,5,9),(11,9,11,0)], com=["Niveau 3 : 12 cadeaux, 4 lutins, plus de sapins."]),
}

def cases_parcours(l):
    x1,y1,x2,y2 = l
    if y1 == y2: return {(x,y1) for x in range(min(x1,x2), max(x1,x2)+1)}
    return {(x1,y) for y in range(min(y1,y2), max(y1,y2)+1)}

def accessibles(obst):
    vu = {TR}; f = deque([TR])
    while f:
        x,y = f.popleft()
        for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
            v=(x+dx,y+dy)
            if 0<=v[0]<W and 0<=v[1]<H and v not in obst and v not in vu:
                vu.add(v); f.append(v)
    return vu

def verifier(carte, lutins):
    obst = {(x,y) for y in range(H) for x in range(W) if carte[y][x]=='S'}
    objets = {(x,y) for y in range(H) for x in range(W) if carte[y][x] in 'CHK'}
    assert TR not in obst and carte[9][0]=='.'
    for l in lutins:
        p = cases_parcours(l)
        assert not (p & obst), ("sapin sur parcours", l)
        assert TR not in p
    acc = accessibles(obst)
    assert objets <= acc, "objet inaccessible"
    libres = {(x,y) for x in range(W) for y in range(H)} - obst
    assert libres == acc, "zone fermée"

def generer(n):
    nbL = 3 if n<=6 else 4 if n<=10 else 5 if n<=14 else 6
    nbC = min(14, 10 + (n-4)//3)
    nbS = 12 + (n-4)
    while True:
        nbH = (nbL+1)//2; nbV = nbL//2
        lignes = sorted(rnd.sample(range(0,9), 9))
        # lignes espacées d'au moins 2
        choix=[]; 
        for y in rnd.sample(range(0,9),9):
            if all(abs(y-c)>=2 for c in choix): choix.append(y)
            if len(choix)==nbH: break
        cols=[]
        for x in rnd.sample(range(2,15),13):
            if all(abs(x-c)>=2 for c in cols): cols.append(x)
            if len(cols)==nbV: break
        if len(choix)<nbH or len(cols)<nbV: continue
        lutins=[]
        for y in choix:
            xa = rnd.randint(0,3) if y < 8 else rnd.randint(2,4); xb = rnd.randint(10,14)
            lutins.append((xa,y,xb,y) if rnd.random()<.5 else (xb,y,xa,y))
        for x in cols:
            ya = rnd.randint(0,2); yb = rnd.randint(7,9)
            lutins.append((x,ya,x,yb) if rnd.random()<.5 else (x,yb,x,ya))
        rnd.shuffle(lutins)
        chemin=set().union(*[cases_parcours(l) for l in lutins])
        if TR in chemin: continue
        proche = {(0,9),(1,9),(0,8),(1,8),(2,9),(0,7)}
        libres=[(x,y) for x in range(W) for y in range(H) if (x,y) not in chemin and (x,y) not in proche]
        rnd.shuffle(libres)
        obst=set(libres[:nbS]); reste=[c for c in libres[nbS:] if abs(c[0]-0)+abs(c[1]-9) > 2]
        if len(reste) < nbC+2: continue
        cad=reste[:nbC]; h=reste[nbC]; k=reste[nbC+1]
        carte=[['.']*W for _ in range(H)]
        for x,y in obst: carte[y][x]='S'
        for x,y in cad: carte[y][x]='C'
        carte[h[1]][h[0]]='H'; carte[k[1]][k[0]]='K'
        carte=[''.join(r) for r in carte]
        try: verifier(carte, lutins)
        except AssertionError: continue
        duree = int(round((nbC*14 + 30 - 2*(n-4))/10.0))*10
        return dict(duree=duree, carte=carte, lutins=lutins,
                    com=[f"Niveau {n} : {nbC} cadeaux, {nbL} lutins, {nbS} sapins, une grande hotte et un cookie."])

niveaux = dict(MANUELS)
for n in range(4, 21): niveaux[n] = generer(n)
for n,d in niveaux.items(): verifier(d['carte'], d['lutins'])

out=[]
for n in range(1,21):
    d=niveaux[n]
    out.append(f"    case {n}:\n        // {d['com'][0]}\n        m_dureeSecondes = {d['duree']};\n        lireCarte( QStringList()")
    for i,l in enumerate(d['carte']):
        out.append(f'            << "{l}"' + (" );" if i==9 else ""))
    out.append("        m_parcoursLutins")
    for i,(a,b,c,e) in enumerate(d['lutins']):
        out.append(f"            << QLine( {a}, {b}, {c}, {e} )" + (";" if i==len(d['lutins'])-1 else ""))
    out.append("        break;\n")
code_niveaux="\n".join(out)

cpp = open(sys.argv[1],encoding='utf-8').read().replace("@@NIVEAUX@@", code_niveaux)
open(sys.argv[2],'w',encoding='utf-8').write(cpp)
for n in range(1,21):
    d=niveaux[n]; c=''.join(d['carte'])
    print(f"niveau {n:2d}: {c.count('C'):2d} cadeaux {len(d['lutins'])} lutins {c.count('S'):2d} sapins H={c.count('H')} K={c.count('K')} {d['duree']} s")
