#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
=============================================================================
Testador de Exercícios AED III - Interface Gráfica 3 Colunas
=============================================================================
Autor: Anderson Henrique da Silva
Instituição: IFSULDEMINAS - Campus Muzambinho
Disciplina: AED III - Algoritmos e Estruturas de Dados III
Professor: Ricardo Martins
=============================================================================
"""

import tkinter as tk
from tkinter import ttk, scrolledtext, messagebox
import subprocess
import os
import threading
from pathlib import Path
import re


class ExerciseTestRunner:
    def __init__(self, root):
        self.root = root
        self.root.title("AED III - Testador de Exercícios | Anderson Henrique da Silva")
        self.root.geometry("1400x800")
        self.root.minsize(1200, 600)

        # Cores do tema
        self.colors = {
            'bg_dark': '#1e1e1e',
            'bg_medium': '#252526',
            'bg_light': '#2d2d2d',
            'fg': '#d4d4d4',
            'accent': '#4CAF50',
            'accent2': '#2196F3',
            'border': '#3c3c3c',
            'selection': '#264f78',
            'keyword': '#569cd6',
            'string': '#ce9178',
            'comment': '#6a9955',
            'number': '#b5cea8',
        }

        self.root.configure(bg=self.colors['bg_dark'])

        # Diretório base
        self.base_dir = Path(__file__).parent

        # Categorias
        self.categories = {
            "hash": {
                "name": "📊 Tabela Hash",
                "icon": "📊"
            },
            "estruturas": {
                "name": "🏗️ Estruturas C++",
                "icon": "🏗️"
            },
            "permutacao": {
                "name": "🔄 Permutação",
                "icon": "🔄"
            },
            "backtracking": {
                "name": "🔙 Backtracking",
                "icon": "🔙"
            },
            "mochila": {
                "name": "🎒 Problema da Mochila",
                "icon": "🎒"
            }
        }

        # Processo atual
        self.current_process = None
        self.current_file = None

        self.setup_styles()
        self.setup_ui()
        self.load_exercises()

    def setup_styles(self):
        """Configura estilos ttk"""
        style = ttk.Style()
        style.theme_use('clam')

        # Frame
        style.configure('Dark.TFrame', background=self.colors['bg_dark'])
        style.configure('Medium.TFrame', background=self.colors['bg_medium'])

        # Labels
        style.configure('Dark.TLabel',
                       background=self.colors['bg_dark'],
                       foreground=self.colors['fg'],
                       font=('Segoe UI', 10))
        style.configure('Header.TLabel',
                       background=self.colors['bg_dark'],
                       foreground=self.colors['accent'],
                       font=('Segoe UI', 12, 'bold'))
        style.configure('Title.TLabel',
                       background=self.colors['bg_medium'],
                       foreground=self.colors['fg'],
                       font=('Segoe UI', 11, 'bold'))

        # Buttons
        style.configure('Action.TButton',
                       font=('Segoe UI', 10),
                       padding=5)

    def setup_ui(self):
        """Configura a interface principal"""
        # Header
        self.create_header()

        # Container principal com 3 colunas
        main_container = ttk.Frame(self.root, style='Dark.TFrame')
        main_container.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        # Configurar grid com 3 colunas
        main_container.columnconfigure(0, weight=1, minsize=250)  # Menu
        main_container.columnconfigure(1, weight=2, minsize=400)  # Código
        main_container.columnconfigure(2, weight=2, minsize=400)  # Execução
        main_container.rowconfigure(0, weight=1)

        # Coluna 1: Menu de seleção
        self.create_menu_column(main_container)

        # Coluna 2: Visualizador de código
        self.create_code_column(main_container)

        # Coluna 3: Execução
        self.create_execution_column(main_container)

        # Status bar
        self.create_status_bar()

    def create_header(self):
        """Cria o cabeçalho"""
        header = tk.Frame(self.root, bg=self.colors['bg_medium'], height=60)
        header.pack(fill=tk.X, padx=5, pady=(5, 0))
        header.pack_propagate(False)

        # Título
        title = tk.Label(header,
                        text="🎓 AED III - Algoritmos e Estruturas de Dados III",
                        font=('Segoe UI', 16, 'bold'),
                        fg=self.colors['accent'],
                        bg=self.colors['bg_medium'])
        title.pack(side=tk.LEFT, padx=15, pady=10)

        # Info
        info_frame = tk.Frame(header, bg=self.colors['bg_medium'])
        info_frame.pack(side=tk.RIGHT, padx=15)

        info1 = tk.Label(info_frame,
                        text="IFSULDEMINAS - Campus Muzambinho",
                        font=('Segoe UI', 9),
                        fg=self.colors['fg'],
                        bg=self.colors['bg_medium'])
        info1.pack(anchor='e')

        info2 = tk.Label(info_frame,
                        text="Prof. Ricardo Martins | Autor: Anderson Henrique",
                        font=('Segoe UI', 9),
                        fg='#888888',
                        bg=self.colors['bg_medium'])
        info2.pack(anchor='e')

    def create_menu_column(self, parent):
        """Cria a coluna do menu (esquerda)"""
        menu_frame = tk.Frame(parent, bg=self.colors['bg_medium'], relief=tk.FLAT)
        menu_frame.grid(row=0, column=0, sticky='nsew', padx=(0, 2))

        # Título da coluna
        title_frame = tk.Frame(menu_frame, bg=self.colors['bg_light'], height=40)
        title_frame.pack(fill=tk.X)
        title_frame.pack_propagate(False)

        title = tk.Label(title_frame,
                        text="📁 EXERCÍCIOS",
                        font=('Segoe UI', 11, 'bold'),
                        fg=self.colors['fg'],
                        bg=self.colors['bg_light'])
        title.pack(side=tk.LEFT, padx=10, pady=8)

        # Treeview para exercícios
        tree_frame = tk.Frame(menu_frame, bg=self.colors['bg_medium'])
        tree_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        # Scrollbar
        scrollbar = ttk.Scrollbar(tree_frame)
        scrollbar.pack(side=tk.RIGHT, fill=tk.Y)

        # Treeview
        self.exercise_tree = ttk.Treeview(tree_frame,
                                          yscrollcommand=scrollbar.set,
                                          show='tree',
                                          selectmode='browse')
        self.exercise_tree.pack(fill=tk.BOTH, expand=True)
        scrollbar.config(command=self.exercise_tree.yview)

        # Configurar cores do treeview
        self.exercise_tree.tag_configure('category', font=('Segoe UI', 10, 'bold'))
        self.exercise_tree.tag_configure('exercise', font=('Segoe UI', 9))

        # Bind de seleção
        self.exercise_tree.bind('<<TreeviewSelect>>', self.on_exercise_select)
        self.exercise_tree.bind('<Double-1>', self.on_exercise_double_click)

    def create_code_column(self, parent):
        """Cria a coluna do código (meio)"""
        code_frame = tk.Frame(parent, bg=self.colors['bg_medium'])
        code_frame.grid(row=0, column=1, sticky='nsew', padx=2)

        # Título
        title_frame = tk.Frame(code_frame, bg=self.colors['bg_light'], height=40)
        title_frame.pack(fill=tk.X)
        title_frame.pack_propagate(False)

        self.code_title = tk.Label(title_frame,
                                   text="📝 CÓDIGO FONTE",
                                   font=('Segoe UI', 11, 'bold'),
                                   fg=self.colors['fg'],
                                   bg=self.colors['bg_light'])
        self.code_title.pack(side=tk.LEFT, padx=10, pady=8)

        # Botão compilar
        self.compile_btn = tk.Button(title_frame,
                                     text="🔨 Compilar",
                                     font=('Segoe UI', 9),
                                     bg=self.colors['accent2'],
                                     fg='white',
                                     relief=tk.FLAT,
                                     padx=10,
                                     command=self.compile_exercise)
        self.compile_btn.pack(side=tk.RIGHT, padx=5, pady=5)

        # Área de código
        code_container = tk.Frame(code_frame, bg=self.colors['bg_dark'])
        code_container.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        # Números de linha
        self.line_numbers = tk.Text(code_container,
                                    width=4,
                                    font=('Consolas', 10),
                                    bg=self.colors['bg_light'],
                                    fg='#858585',
                                    relief=tk.FLAT,
                                    state=tk.DISABLED,
                                    padx=5)
        self.line_numbers.pack(side=tk.LEFT, fill=tk.Y)

        # Código
        self.code_text = scrolledtext.ScrolledText(code_container,
                                                    wrap=tk.NONE,
                                                    font=('Consolas', 10),
                                                    bg=self.colors['bg_dark'],
                                                    fg=self.colors['fg'],
                                                    insertbackground='white',
                                                    relief=tk.FLAT,
                                                    padx=10,
                                                    pady=5)
        self.code_text.pack(fill=tk.BOTH, expand=True)

        # Scrollbar horizontal
        h_scroll = ttk.Scrollbar(code_frame, orient=tk.HORIZONTAL, command=self.code_text.xview)
        h_scroll.pack(fill=tk.X)
        self.code_text.config(xscrollcommand=h_scroll.set)

        # Bind para atualizar números de linha
        self.code_text.bind('<KeyRelease>', self.update_line_numbers)
        self.code_text.bind('<MouseWheel>', self.sync_scroll)

        # Configurar tags para syntax highlighting
        self.setup_syntax_tags()

    def create_execution_column(self, parent):
        """Cria a coluna de execução (direita)"""
        exec_frame = tk.Frame(parent, bg=self.colors['bg_medium'])
        exec_frame.grid(row=0, column=2, sticky='nsew', padx=(2, 0))

        # Título
        title_frame = tk.Frame(exec_frame, bg=self.colors['bg_light'], height=40)
        title_frame.pack(fill=tk.X)
        title_frame.pack_propagate(False)

        title = tk.Label(title_frame,
                        text="▶️ EXECUÇÃO",
                        font=('Segoe UI', 11, 'bold'),
                        fg=self.colors['fg'],
                        bg=self.colors['bg_light'])
        title.pack(side=tk.LEFT, padx=10, pady=8)

        # Botões de controle
        btn_frame = tk.Frame(title_frame, bg=self.colors['bg_light'])
        btn_frame.pack(side=tk.RIGHT, padx=5)

        self.run_btn = tk.Button(btn_frame,
                                 text="▶️ Executar",
                                 font=('Segoe UI', 9),
                                 bg=self.colors['accent'],
                                 fg='white',
                                 relief=tk.FLAT,
                                 padx=10,
                                 command=self.run_exercise)
        self.run_btn.pack(side=tk.LEFT, padx=2, pady=5)

        self.stop_btn = tk.Button(btn_frame,
                                  text="⏹️ Parar",
                                  font=('Segoe UI', 9),
                                  bg='#f44336',
                                  fg='white',
                                  relief=tk.FLAT,
                                  padx=10,
                                  state=tk.DISABLED,
                                  command=self.stop_execution)
        self.stop_btn.pack(side=tk.LEFT, padx=2, pady=5)

        self.clear_btn = tk.Button(btn_frame,
                                   text="🗑️",
                                   font=('Segoe UI', 9),
                                   bg=self.colors['bg_dark'],
                                   fg='white',
                                   relief=tk.FLAT,
                                   padx=8,
                                   command=self.clear_output)
        self.clear_btn.pack(side=tk.LEFT, padx=2, pady=5)

        # Área de saída
        output_frame = tk.Frame(exec_frame, bg=self.colors['bg_dark'])
        output_frame.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        self.output_text = scrolledtext.ScrolledText(output_frame,
                                                      wrap=tk.WORD,
                                                      font=('Consolas', 10),
                                                      bg=self.colors['bg_dark'],
                                                      fg='#00ff00',
                                                      insertbackground='white',
                                                      relief=tk.FLAT,
                                                      padx=10,
                                                      pady=5)
        self.output_text.pack(fill=tk.BOTH, expand=True)

        # Frame de entrada
        input_frame = tk.Frame(exec_frame, bg=self.colors['bg_medium'], height=40)
        input_frame.pack(fill=tk.X, padx=5, pady=(0, 5))

        input_label = tk.Label(input_frame,
                              text="Entrada:",
                              font=('Segoe UI', 9),
                              fg=self.colors['fg'],
                              bg=self.colors['bg_medium'])
        input_label.pack(side=tk.LEFT, padx=5)

        self.input_entry = tk.Entry(input_frame,
                                    font=('Consolas', 10),
                                    bg=self.colors['bg_dark'],
                                    fg=self.colors['fg'],
                                    insertbackground='white',
                                    relief=tk.FLAT)
        self.input_entry.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=5, pady=5)
        self.input_entry.bind('<Return>', self.send_input)

        send_btn = tk.Button(input_frame,
                            text="📤",
                            font=('Segoe UI', 9),
                            bg=self.colors['accent'],
                            fg='white',
                            relief=tk.FLAT,
                            padx=8,
                            command=self.send_input)
        send_btn.pack(side=tk.RIGHT, padx=5, pady=5)

    def create_status_bar(self):
        """Cria a barra de status"""
        status_frame = tk.Frame(self.root, bg=self.colors['bg_light'], height=25)
        status_frame.pack(fill=tk.X, side=tk.BOTTOM)
        status_frame.pack_propagate(False)

        self.status_var = tk.StringVar(value="✅ Pronto - Selecione um exercício para começar")
        status_label = tk.Label(status_frame,
                               textvariable=self.status_var,
                               font=('Segoe UI', 9),
                               fg=self.colors['fg'],
                               bg=self.colors['bg_light'])
        status_label.pack(side=tk.LEFT, padx=10, pady=3)

        # Info de compilação
        self.compile_status = tk.Label(status_frame,
                                       text="",
                                       font=('Segoe UI', 9),
                                       fg='#888888',
                                       bg=self.colors['bg_light'])
        self.compile_status.pack(side=tk.RIGHT, padx=10, pady=3)

    def setup_syntax_tags(self):
        """Configura tags para syntax highlighting"""
        self.code_text.tag_configure('keyword', foreground=self.colors['keyword'])
        self.code_text.tag_configure('string', foreground=self.colors['string'])
        self.code_text.tag_configure('comment', foreground=self.colors['comment'])
        self.code_text.tag_configure('number', foreground=self.colors['number'])
        self.code_text.tag_configure('preprocessor', foreground='#c586c0')
        self.code_text.tag_configure('type', foreground='#4ec9b0')

    def load_exercises(self):
        """Carrega exercícios no treeview"""
        for folder, info in self.categories.items():
            folder_path = self.base_dir / folder
            if folder_path.exists():
                # Adicionar categoria
                category_id = self.exercise_tree.insert('', 'end',
                                                        text=f"  {info['name']}",
                                                        tags=('category',),
                                                        open=True)

                # Adicionar exercícios
                cpp_files = sorted(folder_path.glob("*.cpp"))
                for cpp_file in cpp_files:
                    # Extrair nome bonito do arquivo
                    name = cpp_file.stem
                    # Formatar nome
                    display_name = self.format_exercise_name(name)

                    self.exercise_tree.insert(category_id, 'end',
                                             text=f"    {display_name}",
                                             values=(str(cpp_file),),
                                             tags=('exercise',))

    def format_exercise_name(self, name):
        """Formata o nome do exercício para exibição"""
        # ex01_hash_encadeamento -> 01. Hash Encadeamento
        parts = name.split('_', 1)
        if len(parts) == 2:
            num = parts[0].replace('ex', '')
            desc = parts[1].replace('_', ' ').title()
            return f"{num}. {desc}"
        return name

    def on_exercise_select(self, event):
        """Handler de seleção de exercício"""
        selection = self.exercise_tree.selection()
        if not selection:
            return

        item = selection[0]
        values = self.exercise_tree.item(item, 'values')

        if values:  # É um exercício (não categoria)
            filepath = Path(values[0])
            self.load_code(filepath)

    def on_exercise_double_click(self, event):
        """Handler de duplo clique - compila e executa"""
        selection = self.exercise_tree.selection()
        if not selection:
            return

        item = selection[0]
        values = self.exercise_tree.item(item, 'values')

        if values:
            self.compile_and_run()

    def load_code(self, filepath):
        """Carrega o código fonte no editor"""
        self.current_file = filepath

        try:
            with open(filepath, 'r', encoding='utf-8') as f:
                code = f.read()

            # Atualizar título
            self.code_title.config(text=f"📝 {filepath.name}")

            # Limpar e inserir código
            self.code_text.config(state=tk.NORMAL)
            self.code_text.delete(1.0, tk.END)
            self.code_text.insert(1.0, code)

            # Aplicar syntax highlighting
            self.apply_syntax_highlighting()

            # Atualizar números de linha
            self.update_line_numbers()

            # Atualizar status
            self.status_var.set(f"📄 Carregado: {filepath.name}")

            # Verificar se já está compilado
            exe_file = filepath.with_suffix('.out' if os.name != 'nt' else '.exe')
            if exe_file.exists():
                self.compile_status.config(text="✅ Compilado", fg=self.colors['accent'])
            else:
                self.compile_status.config(text="⚠️ Não compilado", fg='#ff9800')

        except Exception as e:
            messagebox.showerror("Erro", f"Erro ao carregar arquivo:\n{e}")

    def apply_syntax_highlighting(self):
        """Aplica syntax highlighting ao código"""
        code = self.code_text.get(1.0, tk.END)

        # Remover tags existentes
        for tag in ['keyword', 'string', 'comment', 'number', 'preprocessor', 'type']:
            self.code_text.tag_remove(tag, 1.0, tk.END)

        # Keywords C++
        keywords = r'\b(if|else|for|while|do|switch|case|break|continue|return|void|int|float|double|char|bool|string|class|struct|public|private|protected|virtual|const|static|new|delete|true|false|nullptr|using|namespace|template|typename|auto|sizeof|typedef|enum)\b'

        # Tipos
        types = r'\b(vector|map|set|multiset|queue|deque|stack|priority_queue|pair|list|bitset|unordered_map|unordered_set)\b'

        # Preprocessor
        preprocessor = r'#\w+'

        # Strings
        strings = r'"[^"]*"'

        # Comentários
        comments_single = r'//.*$'
        comments_multi = r'/\*[\s\S]*?\*/'

        # Números
        numbers = r'\b\d+\.?\d*\b'

        # Aplicar tags
        self.highlight_pattern(keywords, 'keyword')
        self.highlight_pattern(types, 'type')
        self.highlight_pattern(preprocessor, 'preprocessor')
        self.highlight_pattern(strings, 'string')
        self.highlight_pattern(comments_single, 'comment', multiline=True)
        self.highlight_pattern(comments_multi, 'comment')
        self.highlight_pattern(numbers, 'number')

    def highlight_pattern(self, pattern, tag, multiline=False):
        """Aplica tag a um padrão regex"""
        code = self.code_text.get(1.0, tk.END)
        flags = re.MULTILINE if multiline else 0

        for match in re.finditer(pattern, code, flags):
            start = f"1.0+{match.start()}c"
            end = f"1.0+{match.end()}c"
            self.code_text.tag_add(tag, start, end)

    def update_line_numbers(self, event=None):
        """Atualiza os números de linha"""
        self.line_numbers.config(state=tk.NORMAL)
        self.line_numbers.delete(1.0, tk.END)

        # Contar linhas
        line_count = int(self.code_text.index('end-1c').split('.')[0])

        # Gerar números
        line_nums = '\n'.join(str(i) for i in range(1, line_count + 1))
        self.line_numbers.insert(1.0, line_nums)
        self.line_numbers.config(state=tk.DISABLED)

    def sync_scroll(self, event):
        """Sincroniza scroll dos números de linha"""
        self.line_numbers.yview_moveto(self.code_text.yview()[0])

    def compile_exercise(self):
        """Compila o exercício atual"""
        if not self.current_file:
            messagebox.showwarning("Aviso", "Nenhum exercício selecionado!")
            return

        exe_file = self.current_file.with_suffix('.out' if os.name != 'nt' else '.exe')

        self.status_var.set("🔨 Compilando...")
        self.log_output(f"\n{'='*50}\n🔨 Compilando: {self.current_file.name}\n{'='*50}\n")

        def compile_thread():
            try:
                result = subprocess.run(
                    ['g++', '-std=c++17', '-o', str(exe_file), str(self.current_file)],
                    capture_output=True,
                    text=True
                )

                if result.returncode == 0:
                    self.root.after(0, lambda: self.log_output("✅ Compilação bem-sucedida!\n"))
                    self.root.after(0, lambda: self.status_var.set("✅ Compilado com sucesso"))
                    self.root.after(0, lambda: self.compile_status.config(text="✅ Compilado", fg=self.colors['accent']))
                else:
                    self.root.after(0, lambda: self.log_output(f"❌ Erro de compilação:\n{result.stderr}\n"))
                    self.root.after(0, lambda: self.status_var.set("❌ Erro na compilação"))
                    self.root.after(0, lambda: self.compile_status.config(text="❌ Erro", fg='#f44336'))

            except FileNotFoundError:
                self.root.after(0, lambda: messagebox.showerror("Erro", "g++ não encontrado!"))
                self.root.after(0, lambda: self.status_var.set("❌ g++ não encontrado"))

        threading.Thread(target=compile_thread, daemon=True).start()

    def run_exercise(self):
        """Executa o exercício compilado"""
        if not self.current_file:
            messagebox.showwarning("Aviso", "Nenhum exercício selecionado!")
            return

        exe_file = self.current_file.with_suffix('.out' if os.name != 'nt' else '.exe')

        if not exe_file.exists():
            # Compilar primeiro
            self.compile_and_run()
            return

        self.status_var.set("▶️ Executando...")
        self.stop_btn.config(state=tk.NORMAL)
        self.run_btn.config(state=tk.DISABLED)
        self.log_output(f"\n{'='*50}\n▶️ Executando: {exe_file.name}\n{'='*50}\n\n")

        def run_thread():
            try:
                self.current_process = subprocess.Popen(
                    [str(exe_file)],
                    stdin=subprocess.PIPE,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    text=True,
                    bufsize=1
                )

                while True:
                    output = self.current_process.stdout.readline()
                    if output:
                        self.root.after(0, lambda o=output: self.log_output(o))
                    elif self.current_process.poll() is not None:
                        break

                self.root.after(0, lambda: self.log_output(f"\n{'='*50}\n⏹️ Execução finalizada\n{'='*50}\n"))
                self.root.after(0, lambda: self.status_var.set("✅ Execução concluída"))
                self.root.after(0, lambda: self.stop_btn.config(state=tk.DISABLED))
                self.root.after(0, lambda: self.run_btn.config(state=tk.NORMAL))

            except Exception as e:
                self.root.after(0, lambda: self.log_output(f"❌ Erro: {str(e)}\n"))
                self.root.after(0, lambda: self.status_var.set("❌ Erro na execução"))
            finally:
                self.current_process = None
                self.root.after(0, lambda: self.stop_btn.config(state=tk.DISABLED))
                self.root.after(0, lambda: self.run_btn.config(state=tk.NORMAL))

        threading.Thread(target=run_thread, daemon=True).start()

    def compile_and_run(self):
        """Compila e executa"""
        if not self.current_file:
            messagebox.showwarning("Aviso", "Nenhum exercício selecionado!")
            return

        exe_file = self.current_file.with_suffix('.out' if os.name != 'nt' else '.exe')

        self.status_var.set("🚀 Compilando e executando...")
        self.log_output(f"\n{'='*50}\n🚀 Compilando e executando: {self.current_file.name}\n{'='*50}\n")

        def compile_run_thread():
            try:
                # Compilar
                result = subprocess.run(
                    ['g++', '-std=c++17', '-o', str(exe_file), str(self.current_file)],
                    capture_output=True,
                    text=True
                )

                if result.returncode != 0:
                    self.root.after(0, lambda: self.log_output(f"❌ Erro de compilação:\n{result.stderr}\n"))
                    self.root.after(0, lambda: self.status_var.set("❌ Erro na compilação"))
                    return

                self.root.after(0, lambda: self.log_output("✅ Compilação OK\n\n"))
                self.root.after(0, lambda: self.compile_status.config(text="✅ Compilado", fg=self.colors['accent']))
                self.root.after(0, lambda: self.stop_btn.config(state=tk.NORMAL))
                self.root.after(0, lambda: self.run_btn.config(state=tk.DISABLED))

                # Executar
                self.current_process = subprocess.Popen(
                    [str(exe_file)],
                    stdin=subprocess.PIPE,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    text=True,
                    bufsize=1
                )

                while True:
                    output = self.current_process.stdout.readline()
                    if output:
                        self.root.after(0, lambda o=output: self.log_output(o))
                    elif self.current_process.poll() is not None:
                        break

                self.root.after(0, lambda: self.log_output(f"\n{'='*50}\n⏹️ Execução finalizada\n{'='*50}\n"))
                self.root.after(0, lambda: self.status_var.set("✅ Execução concluída"))

            except FileNotFoundError:
                self.root.after(0, lambda: messagebox.showerror("Erro", "g++ não encontrado!"))
            except Exception as e:
                self.root.after(0, lambda: self.log_output(f"❌ Erro: {str(e)}\n"))
            finally:
                self.current_process = None
                self.root.after(0, lambda: self.stop_btn.config(state=tk.DISABLED))
                self.root.after(0, lambda: self.run_btn.config(state=tk.NORMAL))

        threading.Thread(target=compile_run_thread, daemon=True).start()

    def stop_execution(self):
        """Para a execução"""
        if self.current_process:
            self.current_process.terminate()
            self.log_output("\n⏹️ Execução interrompida pelo usuário\n")
            self.status_var.set("⏹️ Interrompido")
            self.stop_btn.config(state=tk.DISABLED)
            self.run_btn.config(state=tk.NORMAL)

    def send_input(self, event=None):
        """Envia entrada para o processo"""
        if self.current_process and self.current_process.poll() is None:
            text = self.input_entry.get() + '\n'
            try:
                self.current_process.stdin.write(text)
                self.current_process.stdin.flush()
                self.log_output(f"➡️ {text}")
                self.input_entry.delete(0, tk.END)
            except Exception as e:
                self.log_output(f"❌ Erro ao enviar: {str(e)}\n")
        else:
            messagebox.showinfo("Info", "Nenhum programa em execução")

    def log_output(self, text):
        """Adiciona texto à área de saída"""
        self.output_text.insert(tk.END, text)
        self.output_text.see(tk.END)

    def clear_output(self):
        """Limpa a saída"""
        self.output_text.delete(1.0, tk.END)


def main():
    root = tk.Tk()
    app = ExerciseTestRunner(root)
    root.mainloop()


if __name__ == "__main__":
    main()
