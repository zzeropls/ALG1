import os
import pandas as pd
from matplotlib import pyplot as plt
from matplotlib import ticker as mtick
import argparse
import seaborn as sns

parser = argparse.ArgumentParser()
parser.add_argument('--csv', type=str, required=True)
parser.add_argument('--dir_imagens', type=str, required=True)
args = parser.parse_args()

DIR_RESULTADOS = 'resultados/'
ARQUIVO_RESULTADOS = args.csv
DIR_IMAGENS = args.dir_imagens
EXPERIMENTOS = ['variando_W', 'variando_Q']
VARIAVEIS = ['W', 'Q']
DIR_SALVAMENTO = f'{DIR_RESULTADOS}{DIR_IMAGENS}/'

def gerar_extra(df):
    fig, ax = plt.subplots(nrows=1, ncols=1, figsize=(8, 5))
    exp = 'variando_Q'
    var = 'Q'
    abordagem = 'Divisao e Conquista'
    tempos = df[(df['Experimento'] == exp) & (df['Abordagem'] == abordagem)][[var, 'Mediana_Tempo_ns']]
    tempos['Mediana_Tempo_ms'] = tempos['Mediana_Tempo_ns'] / 1_000_000

    sns.lineplot(data=tempos,
                x=var,
                y='Mediana_Tempo_ms',
                linewidth=2,
                color='deeppink',
                marker='s',
                ax=ax,
                label='Abordagem de Divisão e Conquista')

    # Format Y-axis
    ax.yaxis.set_major_formatter(mtick.StrMethodFormatter("{x:.1f}"))
    # Format X-axis
    ax.xaxis.set_major_formatter(mtick.StrMethodFormatter("{x:.0f}"))
    t = tempos[var].unique()
    dif = t[1] - t[0]
    ax.set_xticks([x for x in t if ((x - t[0])/dif)%2==1])
    if var == 'W':
        ax.set_xlabel('Número de Colunas (W)')
        ax.set_title('Impacto do Número de Colunas no Tempo de Execução')
    else:
        ax.set_xlabel('Número de Consultas (Q)')
        ax.set_title('Impacto do Número de Consultas no Tempo de Execução')
    ax.set_ylabel('Mediana do Tempo de Execução (ms)')
    ax.legend()
    ax.grid(True)

    plt.savefig(f'{DIR_SALVAMENTO}variando_{var}_extra.png')

def main():
    os.makedirs(DIR_SALVAMENTO, exist_ok=True)

    df = pd.read_csv(DIR_RESULTADOS + ARQUIVO_RESULTADOS)
    print(df)

    for exp, var in zip(EXPERIMENTOS, VARIAVEIS):
        # tempos

        fig, ax = plt.subplots(nrows=1, ncols=1, figsize=(8, 5))
        tempos = df[df['Experimento'] == exp][['Abordagem', var, 'Mediana_Tempo_ns']]
        tempos['Mediana_Tempo_ns'] = tempos['Mediana_Tempo_ns'] / 1_000_000_000

        sns.lineplot(data=tempos,
                     x=var,
                     y='Mediana_Tempo_ns',
                     linewidth=2,
                     hue='Abordagem', 
                     palette=['mediumorchid', 'deeppink'],
                     style='Abordagem',
                     markers={'Guloso': 'o', 'Divisao e Conquista': 's'},
                     ax=ax)

        # Format Y-axis
        ax.yaxis.set_major_formatter(mtick.StrMethodFormatter("{x:.1f}"))
        # Format X-axis
        ax.xaxis.set_major_formatter(mtick.StrMethodFormatter("{x:.0f}"))
        t = tempos[var].unique()
        dif = t[1] - t[0]
        ax.set_xticks([x for x in t if ((x - t[0])/dif)%2==1])
        if var == 'W':
            ax.set_xlabel('Número de Colunas (W)')
            ax.set_title('Impacto do Número de Colunas no Tempo de Execução')
        else:
            ax.set_xlabel('Número de Consultas (Q)')
            ax.set_title('Impacto do Número de Consultas no Tempo de Execução')
        ax.set_ylabel('Mediana do Tempo de Execução (s)')
        ax.legend(title='Abordagens')
        ax.grid(True)

        plt.savefig(f'{DIR_SALVAMENTO}variando_{var}_tempos.png')

        # memorias

        fig, ax = plt.subplots(nrows=1, ncols=1, figsize=(8, 5))
        memorias = df[df['Experimento'] == exp][['Abordagem', var, 'Mediana_Memoria_KB']]

        sns.lineplot(data=memorias,
                        x=var,
                        y='Mediana_Memoria_KB',
                        linewidth=2,
                        hue='Abordagem', 
                        palette=['mediumorchid', 'deeppink'],
                        style='Abordagem',
                        markers={'Guloso': 'o', 'Divisao e Conquista': 's'},
                        ax=ax)

        # Format Y-axis
        ax.yaxis.set_major_formatter(mtick.StrMethodFormatter("{x:.0f}"))
        # Format X-axis
        ax.xaxis.set_major_formatter(mtick.StrMethodFormatter("{x:.0f}"))
        t = memorias[var].unique()
        dif = t[1] - t[0]
        ax.set_xticks([x for x in t if ((x - t[0])/dif)%2==1])
        if var == 'W':
            ax.set_xlabel('Número de Colunas (W)')
            ax.set_title('Impacto do Número de Colunas no Uso de Memória')
        else:
            ax.set_xlabel('Número de Consultas (Q)')
            ax.set_title('Impacto do Número de Consultas no Uso de Memória')
        ax.set_ylabel('Mediana do Uso de Memória (KB)')
        ax.legend(title='Abordagens')
        ax.grid(True)

        plt.savefig(f'{DIR_SALVAMENTO}variando_{var}_mem.png')

    gerar_extra(df)


if __name__ == "__main__":
    main()