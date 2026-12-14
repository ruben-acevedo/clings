#!/usr/bin/env bash
# clings: exercícios de C no estilo rustlings.
# Uso: ./clings.sh           -> roda até o primeiro exercício pendente
#      ./clings.sh dica      -> mostra as dicas do exercício atual
#      ./clings.sh lista     -> mostra o progresso
#      ./clings.sh verifica  -> (manutenção) todo gabarito passa e todo exercício começa falhando
set -u
cd "$(dirname "$0")"
MARCA="EU AINDA NAO TERMINEI"
CFLAGS="-std=c11 -Wall -Wextra -Werror -g -pthread -fsanitize=address,undefined -fno-sanitize-recover=all"
BIN=$(mktemp); trap 'rm -f "$BIN"' EXIT
modo="${1:-}"

# $1 = arquivo .c, ou pasta com vários .c (exercícios de múltiplos arquivos)
passa() {
  local fontes=("$1"); [ -d "$1" ] && fontes=("$1"/*.c)
  gcc $CFLAGS "${fontes[@]}" -o "$BIN" 2>&1 || return 1
  # subshell com stderr descartado: esconde o aviso "Aborted" do bash (a saída do programa vai para stdout)
  ( ASAN_OPTIONS=detect_leaks=1 timeout 20 "$BIN" 2>&1; exit $? ) 2>/dev/null
}

# Feito = sem a marca e passando. O resultado fica em cache (.ok/) até o arquivo mudar.
feito() {
  grep -rqE "^// $MARCA[[:space:]]*\$" "$1" && return 1
  local selo=".ok/$(basename "$1")"
  [ -e "$selo" ] && [ -z "$(find "$1" -newer "$selo")" ] && return 0
  mkdir -p .ok; passa "$1" >/dev/null && touch "$selo"
}

if [ "$modo" = verifica ]; then
  ruim=0
  for f in exercicios/*; do
    g="gabarito/${f#exercicios/}"
    passa "$g" >/dev/null || { echo "gabarito não passa: $g"; ruim=1; }
    passa "$f" >/dev/null && { echo "exercício já começa passando: $f"; ruim=1; }
  done
  [ $ruim = 0 ] && echo "ok"
  exit $ruim
fi

for f in exercicios/*; do
  if feito "$f"; then
    [ "$modo" = lista ] && echo "✅ $f"
    continue
  fi
  case "$modo" in
    lista) echo "⏳ $f"; continue ;;
    dica)  echo "💡 $f"; grep -rh '^// DICA: ' "$f" | sed 's|^// DICA: ||'; exit 0 ;;
  esac
  echo "❌ Exercício atual: $f"; echo
  out=$(passa "$f"); rc=$?
  echo "$out"; echo
  if [ $rc = 0 ]; then
    echo "Compila e passa! Apague a linha '// $MARCA' para avançar."
  else
    [ $rc = 124 ] && echo "Passou de 20 segundos: será um laço infinito?"
    echo "Ainda não passa. Edite o arquivo e rode de novo (ou: ./clings.sh dica)."
  fi
  exit 1
done
[ "$modo" = lista ] || echo "🎉 Todos os exercícios concluídos!"
