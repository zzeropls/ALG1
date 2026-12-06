# coding: utf-8

import random 
from pathlib import Path
random.seed(42)

DIR_EXPERIMENTOS = 'experimentos/'

def teste1():
    #Teste 1 - Variando W

    H = 5
    W_inicial = 500
    W_incremento = 500
    Q = 2000
    nome_teste = 'variando_W/'
    num_testes = 20

    dir = DIR_EXPERIMENTOS + nome_teste
    pasta = Path(dir)
    pasta.mkdir(parents=True, exist_ok=True)

    with open(dir + 'configuracoes', 'w') as f:
        f.write("Configurações de Teste:\n")
        f.write(f"H = {H}\nQ = {Q}\n")
        for t in range(num_testes):
            f.write(f'W{t+1} = {W_inicial + W_incremento * t}')
            if(t+1 < num_testes): 
                f.write(', ')
            if((t+1) % 10 == 0):
                f.write('\n')

    for t in range(num_testes):
        nome = f'{dir}/teste{t+1}.txt'
        
        with open(nome, 'w') as f:
            W = W_inicial + t * W_incremento
            f.write(f'teste: {t+1} Q: {Q} W: {W}\n\n')
            f.write(f'{H} {W}\n')
            # matriz
            for i in range(H):
                for j in range(W):
                    f.write(f'{random.randint(0, 1_000_000)} ')
                f.write('\n')
            
            f.write(f'{Q}\n')
            # consultas
            for q in range(Q):
                c1 = random.randint(1, W)
                c2 = random.randint(1, W)
                l1 = random.randint(1, H)
                l2 = random.randint(1, H)

                f.write(f'{l1} {c1} {l2} {c2}\n')

def teste2():
    #Teste 2 - Variando consultas

    H = 5
    W = 2000
    Q_inicial = 2500
    Q_incremento = 2500
    nome_teste = 'variando_Q/'
    num_testes = 20

    dir = DIR_EXPERIMENTOS + nome_teste
    pasta = Path(dir)
    pasta.mkdir(parents=True, exist_ok=True)

    with open(dir + 'configuracoes', 'w') as f:
            f.write('Configurações de Teste:\n')
            f.write(f'H = {H}\nW = {W}\n')
            for t in range(num_testes):
                f.write(f'Q{t+1} = {Q_inicial + Q_incremento * t}')
                if(t+1 < num_testes):
                    f.write(', ')
                if((t+1) % 10 == 0):
                    f.write('\n')

    for t in range(num_testes):
        nome = f'{dir}/teste{t+1}.txt'

        with open(nome, 'w') as f:
            Q = Q_inicial + t * Q_incremento
            f.write(f'teste: {t+1} Q: {Q} W: {W}\n\n')
            f.write(f'{H} {W}\n')
            # matriz
            for i in range(H):
                for j in range(W):
                    f.write(f'{random.randint(0, 1_000_000)} ')
                f.write('\n')

            f.write(f'{Q}\n')
            # consultas
            for q in range(Q):
                c1 = random.randint(1, W)
                c2 = random.randint(1, W)
                l1 = random.randint(1, H)
                l2 = random.randint(1, H)

                f.write(f'{l1} {c1} {l2} {c2}\n')

def main():
    teste1()
    teste2()


if __name__ == "__main__":
    main()