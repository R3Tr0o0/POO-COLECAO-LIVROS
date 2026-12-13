.PHONY: all roda verifica limpa
QT_PREFIX =
ifneq ($(MINGW_PREFIX),)
QT_PREFIX = -DCMAKE_PREFIX_PATH=$(MINGW_PREFIX)
endif
all:
	cmake -S . -B build $(QT_PREFIX)
	cmake --build build
roda: all
	./build/biblioteca_terminal
verifica: all
	./build/biblioteca_terminal | tee build/saida.txt
	tail -n 1 build/saida.txt | grep -qx 'vivos=0'
limpa:
	cmake -E rm -rf build
