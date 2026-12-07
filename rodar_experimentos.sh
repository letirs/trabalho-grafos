#!/usr/bin/env bash
# Executa todos os experimentos do Trabalho 2 (DCC059) - AG com minimo de vertices de ramificacao
# Uso: ./rodar_experimentos.sh            (roda todas as instancias em instancias/)
#      ./rodar_experimentos.sh inst1.txt  (roda so as instancias informadas)

set -u

ALFAS_RAND=(0.1 0.3 0.5)     # 3 valores de alfa (ajuste conforme seu algoritmo)
ALFAS_REATIVO="0.1,0.3,0.5"  # conjunto de alfas do reativo
ITER_RAND=50                 # minimo 30
ITER_REAT=300                # minimo 300
BLOCO=30                     # entre 30 e 50
SEMENTES=(1 2 3 4 5 6 7 8 9 10)   # 10 execucoes, uma semente diferente cada

SAIDA="resultados"
CSV="$SAIDA/experimentos.csv"
mkdir -p "$SAIDA/logs"

# 1) compilar e verificar
make clean && make || { echo "Falha na compilacao"; exit 1; }
make test || { echo "Verificador falhou"; exit 1; }

if [ $# -gt 0 ]; then INSTANCIAS=("$@"); else INSTANCIAS=(instancias_grandes/*.txt); fi

echo "instancia,algoritmo,alfa,iteracoes,bloco,semente,tempo_s,saida_resumo" > "$CSV"

rodar() {
  # args: instancia algoritmo alfa iteracoes bloco semente  -- comando...
  local inst="$1" alg="$2" alfa="$3" it="$4" bl="$5" sem="$6"; shift 6
  [ "$1" = "--" ] && shift
  local nome; nome=$(basename "$inst" .txt)
  local log="$SAIDA/logs/${nome}_${alg}_${alfa//,/-}_${sem}.log"
  local t0 t1
  t0=$(date +%s.%N)
  "$@" > "$log" 2>&1
  t1=$(date +%s.%N)
  local tempo; tempo=$(echo "$t1 - $t0" | bc -l)
  local resumo; resumo=$(tail -n 1 "$log" | tr ',' ';')
  if grep -q "<instancia>" "$log" || [ ! -s "$log" ]; then
    echo "ERRO: execucao invalida (veja $log). Comando: $*"; exit 1
  fi
  echo "$nome,$alg,${alfa//,/;},$it,$bl,$sem,$tempo,\"$resumo\"" >> "$CSV"
}

for inst in "${INSTANCIAS[@]}"; do
  echo ">>> Instancia: $inst"

  # guloso (deterministico, mas repetido 10x para tempo medio)
  for s in "${SEMENTES[@]}"; do
    rodar "$inst" guloso "" "" "" "$s" -- ./grafos "$inst" guloso "$s"
  done

  # randomizado: 3 alfas x 10 sementes
  for a in "${ALFAS_RAND[@]}"; do
    for s in "${SEMENTES[@]}"; do
      rodar "$inst" randomizado "$a" "$ITER_RAND" "" "$s" -- \
        ./grafos "$inst" randomizado "$a" "$ITER_RAND" "$s"
    done
  done

  # reativo: 10 sementes
  for s in "${SEMENTES[@]}"; do
    rodar "$inst" reativo "$ALFAS_REATIVO" "$ITER_REAT" "$BLOCO" "$s" -- \
      ./grafos "$inst" reativo "$ALFAS_REATIVO" "$ITER_REAT" "$BLOCO" "$s"
  done
done

echo "Concluido. Logs em $SAIDA/logs e resumo em $CSV"