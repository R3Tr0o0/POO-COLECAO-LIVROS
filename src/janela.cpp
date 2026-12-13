#include "biblioteca/janela.hpp"
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <string>

namespace biblioteca {
Janela::Janela(QWidget* pai)
    : QWidget(pai), titulo_(new QLineEdit(this)), autor_(new QLineEdit(this)),
      ano_(new QLineEdit(this)), lista_(new QListWidget(this)),
      status_(new QLabel("Pronto", this)) {
    setWindowTitle("Coleção de livros");
    titulo_->setPlaceholderText("Título");
    autor_->setPlaceholderText("Autor");
    ano_->setPlaceholderText("Ano");

    auto* linha1 = new QHBoxLayout;
    linha1->addWidget(titulo_);
    linha1->addWidget(autor_);
    auto* linha2 = new QHBoxLayout;
    linha2->addWidget(ano_);
    auto* adicionar = new QPushButton("Cadastrar", this);
    auto* buscar = new QPushButton("Buscar", this);
    linha2->addWidget(adicionar);
    linha2->addWidget(buscar);

    auto* coluna = new QVBoxLayout(this);
    coluna->addWidget(new QLabel("Livros da coleção", this));
    coluna->addLayout(linha1);
    coluna->addLayout(linha2);
    coluna->addWidget(lista_);
    coluna->addWidget(status_);

    connect(adicionar, &QPushButton::clicked, this, &Janela::cadastrar_livro);
    connect(buscar, &QPushButton::clicked, this, &Janela::buscar_livro);
}

std::string Janela::texto() const { return status_->text().toStdString(); }

void Janela::cadastrar_livro() {
    const std::string titulo = titulo_->text().toStdString();
    const std::string autor = autor_->text().toStdString();
    bool ano_valido = false;
    const int ano = ano_->text().toInt(&ano_valido);
    const auto resultado = servico_.cadastrar(titulo, autor, ano_valido ? ano : 0);

    if (const auto* mensagem = std::get_if<std::string>(&resultado)) {
        status_->setText(QString::fromStdString(*mensagem));
        atualizar_lista();
        return;
    }

    const auto motivo = std::get<Motivo>(resultado);
    const std::string erro = std::string(descrever(motivo));
    status_->setText(QString::fromStdString(erro));
    try {
        exigir_livro(titulo, autor, ano_valido ? ano : 0);
    } catch (const DadoInvalido& excecao) {
        const std::string texto = std::string(excecao.what()) + " [" + std::string(excecao.campo()) + "]";
        QMessageBox::warning(this, "Cadastro recusado", QString::fromStdString(texto));
    } catch (const ErroBiblioteca& excecao) {
        QMessageBox::warning(this, "Cadastro recusado", QString::fromUtf8(excecao.what()));
    }
}

void Janela::buscar_livro() {
    const auto encontrado = servico_.buscar(titulo_->text().toStdString());
    if (encontrado) status_->setText(QString::fromStdString(*encontrado));
    else status_->setText("Livro não encontrado");
}

void Janela::atualizar_lista() {
    lista_->clear();
    for (const auto& item : servico_.acervo()) {
        lista_->addItem(QString::fromStdString(item->resumo()));
    }
}
}
