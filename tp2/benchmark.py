import os
import subprocess
import time
import statistics
import csv
from pathlib import Path
import argparse

parser = argparse.ArgumentParser()
parser.add_argument('--csv', type=str, required=True)
args = parser.parse_args()
DIR_RESULTADOS = 'resultados/'

# ================= CONFIGURAÇÕES =================
EXECUTAVEIS = {
    "Guloso": "./tp02-guloso",
    "Divisao e Conquista": "./tp02-divconq"
}

PASTAS_TESTES = ["experimentos/variando_W", "experimentos/variando_Q"] 
REPETICOES = 10
ARQUIVO_SAIDA = args.csv
# =================================================

def extrair_parametros(caminho_arquivo):
    """Lê a primeira linha do arquivo de teste para extrair Q e W."""
    with open(caminho_arquivo, 'r') as f:
        linha = f.readline().strip()
        partes = linha.split()
        try:
            return partes[1], partes[3], partes[5]
        except IndexError:
            return "?", "?", "?"

def rodar_benchmark():
    resultados = []

    for pasta in PASTAS_TESTES:
        caminho_pasta = Path(pasta)
        if not caminho_pasta.exists():
            print(f"Aviso: Pasta {pasta} não encontrada. Pulando...")
            continue
            
        print(f"\nColetando testes na pasta: {pasta}")
        testes = sorted(caminho_pasta.glob("teste*.txt"), 
                        key=lambda x: int(x.stem.replace('teste', '')))

        for teste_path in testes:
            teste_id, q_val, w_val = extrair_parametros(teste_path)
            print(f"  -> Rodando Teste {teste_id} (Q={q_val}, W={w_val})")
            
            for nome_abordagem, executavel in EXECUTAVEIS.items():
                if not os.path.exists(executavel):
                    print(f"     Erro: Executável {executavel} não encontrado.")
                    continue

                tempos = []
                memorias = []
                
                with open(teste_path, 'r') as f_in:
                    f_in.readline()
                    entrada = f_in.read()
                    for _ in range(REPETICOES):

                        # No Linux, /usr/bin/time -f "%M" mede o pico de RAM (Max RSS) em KB.
                        comando = ["/usr/bin/time", "-f", "%M", executavel]
                        
                        inicio = time.perf_counter_ns()
                        
                        processo = subprocess.run(
                            comando, 
                            input=entrada, 
                            stdout=subprocess.DEVNULL,
                            stderr=subprocess.PIPE,
                            text=True
                        )

                        fim = time.perf_counter_ns()
                        
                        if processo.returncode != 0:
                            print(f"     [!] Erro na execução do {nome_abordagem} (código {processo.returncode}).")
                            break
                            
                        # Tempo em milissegundos
                        tempos.append(fim - inicio)
                        
                        # A saída do /usr/bin/time vai para o stderr
                        linhas_stderr = processo.stderr.strip().split('\n')
                        try:
                            # A última linha do stderr conterá apenas o valor em KB
                            memoria_kb = int(linhas_stderr[-1].strip())
                            memorias.append(memoria_kb)
                        except ValueError:
                            print(f"     [!] Erro ao ler memória: {linhas_stderr[-1]}")
                            memorias.append(0)

                if tempos and memorias:
                    mediana_tempo = statistics.median(tempos)
                    mediana_memoria = statistics.median(memorias)
                    
                    print(f"     {nome_abordagem}: Mediana Tempo = {mediana_tempo} ns | Mediana Memória = {mediana_memoria} KB")
                    
                    resultados.append({
                        "Experimento": caminho_pasta.name,
                        "Teste_ID": teste_id,
                        "Abordagem": nome_abordagem,
                        "Q": q_val,
                        "W": w_val,
                        "Mediana_Tempo_ns": mediana_tempo,
                        "Mediana_Memoria_KB": round(mediana_memoria, 3)
                    })

    if resultados:
        chaves = resultados[0].keys()
        with open(DIR_RESULTADOS + ARQUIVO_SAIDA, 'w', newline='') as f_out:
            writer = csv.DictWriter(f_out, fieldnames=chaves)
            writer.writeheader()
            writer.writerows(resultados)
        print(f"\nBenchmark concluído! Resultados salvos em '{ARQUIVO_SAIDA}'.")

if __name__ == "__main__":
    rodar_benchmark()