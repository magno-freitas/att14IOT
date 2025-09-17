# 📄 Como Converter o Relatório para PDF

## 🔧 Método 1: Script Python (Recomendado)

### Pré-requisitos:
```bash
pip install markdown pdfkit
```

### Instalar wkhtmltopdf:
1. Baixe: https://wkhtmltopdf.org/downloads.html
2. Instale no sistema
3. Adicione ao PATH

### Executar:
```bash
python convert_to_pdf.py
```

## 🌐 Método 2: Navegador (Mais Simples)

### Passo a passo:
1. Abra o arquivo `docs/relatorio.md` no VS Code
2. Instale extensão: "Markdown Preview Enhanced"
3. Pressione `Ctrl+Shift+P`
4. Digite: "Markdown Preview Enhanced: Open Preview"
5. Na preview, clique com botão direito
6. Selecione "Print" ou "Imprimir"
7. Escolha "Salvar como PDF"

## 📱 Método 3: Online

### Usando conversor online:
1. Acesse: https://www.markdowntopdf.com/
2. Cole o conteúdo do arquivo `docs/relatorio.md`
3. Clique em "Convert"
4. Baixe o PDF gerado

## 📋 Método 4: Pandoc (Avançado)

### Instalar Pandoc:
```bash
# Windows (Chocolatey)
choco install pandoc

# Ou baixe: https://pandoc.org/installing.html
```

### Converter:
```bash
pandoc docs/relatorio.md -o docs/relatorio.pdf --pdf-engine=wkhtmltopdf
```

## ✅ Resultado
O PDF será gerado em: `docs/relatorio.pdf`

**Recomendação:** Use o Método 2 (navegador) por ser mais simples e não precisar instalar nada adicional.