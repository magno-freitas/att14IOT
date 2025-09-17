#!/usr/bin/env python3
"""
Script para converter o relatório Markdown para PDF
Requer: pip install markdown pdfkit
"""

import markdown
import pdfkit
import os

def convert_md_to_pdf():
    # Caminhos dos arquivos
    md_file = "docs/relatorio.md"
    html_file = "docs/relatorio.html"
    pdf_file = "docs/relatorio.pdf"
    
    # Ler arquivo Markdown
    with open(md_file, 'r', encoding='utf-8') as f:
        md_content = f.read()
    
    # Converter Markdown para HTML
    html_content = markdown.markdown(md_content, extensions=['toc'])
    
    # Template HTML com estilos
    html_template = f"""
    <!DOCTYPE html>
    <html>
    <head>
        <meta charset="UTF-8">
        <title>Relatório - Sistema IoT ESP32</title>
        <style>
            body {{
                font-family: 'Times New Roman', serif;
                line-height: 1.6;
                margin: 2cm;
                color: #333;
            }}
            h1 {{
                color: #2c3e50;
                border-bottom: 2px solid #3498db;
                padding-bottom: 10px;
                text-align: center;
            }}
            h2 {{
                color: #34495e;
                border-bottom: 1px solid #bdc3c7;
                padding-bottom: 5px;
                margin-top: 30px;
            }}
            h3 {{
                color: #7f8c8d;
                margin-top: 25px;
            }}
            p {{
                text-align: justify;
                margin-bottom: 15px;
            }}
            ul, ol {{
                margin-bottom: 15px;
            }}
            code {{
                background-color: #f8f9fa;
                padding: 2px 4px;
                border-radius: 3px;
                font-family: 'Courier New', monospace;
            }}
            pre {{
                background-color: #f8f9fa;
                padding: 15px;
                border-radius: 5px;
                overflow-x: auto;
            }}
            .page-break {{
                page-break-before: always;
            }}
        </style>
    </head>
    <body>
        {html_content}
    </body>
    </html>
    """
    
    # Salvar HTML temporário
    with open(html_file, 'w', encoding='utf-8') as f:
        f.write(html_template)
    
    # Configurações do PDF
    options = {
        'page-size': 'A4',
        'margin-top': '2cm',
        'margin-right': '2cm',
        'margin-bottom': '2cm',
        'margin-left': '2cm',
        'encoding': "UTF-8",
        'no-outline': None,
        'enable-local-file-access': None
    }
    
    try:
        # Converter HTML para PDF
        pdfkit.from_file(html_file, pdf_file, options=options)
        print(f"✅ PDF criado com sucesso: {pdf_file}")
        
        # Remover arquivo HTML temporário
        os.remove(html_file)
        
    except Exception as e:
        print(f"❌ Erro ao criar PDF: {e}")
        print("💡 Instale wkhtmltopdf: https://wkhtmltopdf.org/downloads.html")

if __name__ == "__main__":
    convert_md_to_pdf()