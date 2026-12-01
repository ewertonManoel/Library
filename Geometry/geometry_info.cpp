==================================================
        REFERENCIA BASICA DE GEOMETRIA 2D
==================================================

1. VETORES, DOT PRODUCT E CROSS PRODUCT
--------------------------------------------------
Vetor AB = B - A = (B.x - A.x, B.y - A.y)
Norma:    |u| = sqrt(x^2 + y^2)
Dist:     dist(A, B) = |B - A|

Dot Product (Produto Escalar):
  u . v = x1*x2 + y1*y2 = |u| * |v| * cos(theta)
  - u . v > 0  -> angulo agudo (< 90 graus)
  - u . v == 0 -> ortogonais (= 90 graus)
  - u . v < 0  -> angulo obtuso (> 90 graus)

Cross Product (Produto Vetorial 2D):
  u x v = x1*y2 - y1*x2 = |u| * |v| * sin(theta)
  - |u x v|     = area do paralelogramo formado por u e v
  - |u x v| / 2 = area do triangulo formado por u e v

Orientacao de A -> B -> C, onde Cross = (B - A) x (C - A):
  - Cross > 0  -> anti-horario (CCW / C esta a esquerda de AB)
  - Cross < 0  -> horario (CW / C esta a direita de AB)
  - Cross == 0 -> colineares

Rotacao de vetor (x, y) no sentido anti-horario:
  - 90 graus:    (-y, x)
  - Angulo a:    (x*cos(a) - y*sin(a), x*sin(a) + y*cos(a))


2. RETAS E SEGMENTOS
--------------------------------------------------
Ponto P na reta AB:
  (B - A) x (P - A) == 0

Ponto P no segmento AB:
  (B - A) x (P - A) == 0  e  (A - P) . (B - P) <= 0

Distancia de ponto P a reta AB:
  |(B - A) x (P - A)| / |B - A|

Equacao geral da reta ax + by + c = 0 passando por P1 e P2:
  a = y1 - y2
  b = x2 - x1
  c = -a*x1 - b*y1

Pontos inteiros no segmento AB (incluindo extremos):
  gcd(|x2 - x1|, |y2 - y1|) + 1


3. POLIGONOS E CONVEXIDADE
--------------------------------------------------
Formula de Shoelace (Area de poligono simples qualquer):
  2 * Area = |sum_{i=0}^{n-1} (P_i x P_{(i+1)%n})|
  (Evitar divisao por 2 ate o final para manter precisao inteira)

Shoelace com Prefix Sum (Area do subpoligono ciclico [l, r]):
  ps[i + 1] = ps[i] + (P_i x P_{(i+1)%n})
  - Se l <= r: val = ps[r] - ps[l]
  - Se l > r:  val = ps[n] - ps[l] + ps[r]
  2 * Area(l, r) = |val + (P_r x P_l)|

Teorema de Pick (Poligono simples com vertices inteiros):
  Area = I + B / 2 - 1
  - B (borda):    sum_{i=0}^{n-1} gcd(|dx_i|, |dy_i|)
  - I (interior): (2 * Area - B + 2) / 2

Soma dos angulos internos (n lados):
  (n - 2) * 180 graus


4. ALGORITMOS E COMPLEXIDADES
--------------------------------------------------
Convex Hull (Andrew's Monotone Chain):
  - Ordena por (x, y) e mantem pilha para casca inferior e superior
  - O(n log n) no geral, O(n) se ja ordenado

Ponto em Poligono Convexo (CCW):
  - O(n):     soma das areas dos triangulos com cada aresta == area total
  - O(log n): busca binaria no setor angular a partir de P_0

Ponto em Qualquer Poligono (Ray Casting):
  - O(n):     semirreta horizontal para +inf contando cruzamentos impares
  - Funciona para qualquer poligono simples (convexo ou concavo, CW ou CCW)

Sweep Radial (Polar Sort sem atan2):
  - Divide plano em 2 metades: [0, 180) -> 0 e [180, 360) -> 1
  - Ordena por half(p) e desempata com p x q > 0 (totalmente inteiro)

Busca Ternaria (Funcoes Unimodais):
  - Continua: ~100 iteracoes dividindo [l, r] em tercos (m1, m2)
