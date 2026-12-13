.PHONY: all roda verifica limpa
all:
	cmake -S . -B build
	cmake --build build
roda: all
	./build/biblioteca_terminal
verifica: all
	./build/biblioteca_terminal | tee build/saida.txt
	tail -n 1 build/saida.txt | grep -qx 'vivos=0'
limpa:
	cmake -E rm -rf build
