# LBF-OS64-BITS-Kernel_5.0_Runtime_7.9
SISTEMA OPERACIONAL  x86-64 BITS

🚀 LBF-OS64 BITS
Sistema Operacional Independente de 64 Bits

<p align="center">
<strong>Kernel 5.0 • Runtime 7.9 • SDK 7.8</strong>
</p>

<p align="center">
<img src="https://img.shields.io/badge/Architecture-x86--64-blue?style=for-the-badge" />
<img src="https://img.shields.io/badge/Kernel-5.0-0078D4?style=for-the-badge" />
<img src="https://img.shields.io/badge/Runtime-7.9-6A5ACD?style=for-the-badge" />
<img src="https://img.shields.io/badge/SDK-7.8-228B22?style=for-the-badge" />
<img src="https://img.shields.io/badge/SMP-Multi--Core%20Real-red?style=for-the-badge" />
<img src="https://img.shields.io/badge/Language-C%20%7C%20Assembly-orange?style=for-the-badge" />
</p>

<p align="center">
<strong>Desenvolvido do zero. Construído para evoluir.</strong>
</p>

🌎 Sobre o projeto

O LBF-OS64 BITS é um sistema operacional experimental desenvolvido do zero para a arquitetura x86-64, utilizando principalmente as linguagens C e Assembly (NASM).

O projeto possui Kernel próprio, gerenciamento de memória, sistema de arquivos FAT32, infraestrutura de armazenamento, drivers de hardware, suporte USB 2.0, subsistema de áudio, ambiente gráfico, comunicação IPC, Runtime, SDK e aplicações nativas executadas em Ring 3.

A arquitetura também conta com suporte a SMP (Symmetric Multiprocessing), permitindo a utilização simultânea de múltiplos núcleos físicos do processador, com distribuição automática das aplicações entre os CPUs disponíveis.

Mais do que desenvolver um sistema operacional, a proposta é construir um ecossistema tecnológico próprio, no qual o Kernel, as bibliotecas, os componentes, as ferramentas e as aplicações trabalham de maneira integrada.

O LBF-OS64 BITS busca oferecer uma plataforma organizada, modular e extensível, permitindo que desenvolvedores compreendam como os recursos do sistema funcionam e criem seus próprios softwares utilizando as interfaces disponibilizadas pela arquitetura.

Nossa filosofia
Independência tecnológica.
Desenvolvimento próprio.
Simplicidade e modularidade.
Organização e abstração.
Componentes reutilizáveis.
Separação entre Kernel e aplicações.
Multiprocessamento real.
Evolução contínua baseada em testes reais.
Documentação técnica e transparência.
Desenvolvimento colaborativo e assistido por Inteligência Artificial.

O objetivo é construir uma tecnologia própria, não apenas reproduzir a experiência de outros sistemas operacionais.

🆕 Principais novidades — Kernel 5.0 / Runtime 7.9

Esta geração apresenta uma evolução importante na arquitetura de multiprocessamento do LBF-OS64 BITS.

O destaque é o novo escalonador SMP, que passa a distribuir automaticamente as aplicações Ring 3 considerando a quantidade de programas já associados a cada núcleo.

Em vez de utilizar apenas uma sequência fixa de distribuição, o sistema identifica o núcleo com menor quantidade de aplicações abertas e direciona o novo processo para ele.

Principais componentes
Subsistema	Versão / recurso
Kernel	5.0
Runtime	7.9
SDK	7.8
SMP	Multiprocessamento simétrico real
CPUs	4 CPUs validados
Ring 3 Multi-Core	Distribuição automática por carga de aplicações
Scheduler	Seleção do CPU com menos aplicações
CPU Affinity	Afinidade por núcleo
Syscall Migration	Migração transparente para BSP
ACPI/MADT	Descoberta de processadores
Local APIC	Controlador por CPU
I/O APIC	Infraestrutura de interrupções
Spinlocks	Sincronização multiprocessador
smp_parallel_for	Paralelização de cargas do Kernel
Memory	Gerenciamento de memória
IPC	Estrutura compartilhada v4.3
IPC Slots	32 slots disponíveis
IPC Window	AppWindowInfo de 128 bytes
IPC Control	Endereço 0x5000
FAT32	Sistema de arquivos
Storage	Gerenciamento de armazenamento
AHCI / SATA	Armazenamento em disco
USB EHCI	Controlador USB 2.0
DSG	Gerenciador de Unidades de Discos
Explorer	Ambiente gráfico e compositor
Games	Jogos nativos
Database	Sistema de banco de dados
MemInfo	Monitoramento de memória
ScanDisk	Diagnóstico de armazenamento
TimeLab	Análise de temporização
UART	Comunicação serial
Intel HDA	Infraestrutura de áudio
WavPlay	Reprodução de áudio WAV
AudPlay	Aplicação de áudio
VidPlay	Aplicação de vídeo
🚀 SMP — Multiprocessamento Simétrico Real

Kernel 5.0 • Multi-Core • Distribuição automática de aplicações Ring 3

O LBF-OS64 BITS agora possui uma arquitetura SMP capaz de utilizar múltiplos núcleos físicos simultaneamente, permitindo executar aplicações nativas em diferentes CPUs.

Essa evolução representa um marco importante no desenvolvimento do projeto.

Nas implementações anteriores, os Application Processors (APs) eram utilizados principalmente para executar workers cooperativos do Kernel em Ring 0.

Posteriormente, foi implementada a distribuição automática de aplicações Ring 3 utilizando Round-Robin atômico.

Na geração Kernel 5.0, o escalonador recebeu uma nova melhoria: a escolha do núcleo de destino passou a considerar a quantidade de aplicações já abertas em cada CPU.

O objetivo é distribuir melhor os programas entre os núcleos, evitando que a criação de novas aplicações dependa apenas de uma sequência fixa.

O LBF-OS64 BITS passa a utilizar uma política de distribuição baseada na quantidade de aplicações associadas a cada núcleo.

Validado em ambiente VirtualBox com quatro CPUs.

1. Novo escalonador — Distribuição inteligente por CPU

A principal evolução do Kernel 5.0 está na escolha do núcleo que receberá uma nova aplicação Ring 3.

Anteriormente, a distribuição utilizava uma sequência Round-Robin:

text
CPU 0 → CPU 1 → CPU 2 → CPU 3 → CPU 0 → ...


Na nova implementação, o escalonador identifica o núcleo com menor quantidade de aplicações abertas.

O novo processo é associado ao CPU que possui menos programas.

Funcionamento
text
create_process()
       |
       v
Consultar quantidade de aplicações
em cada CPU
       |
       v
Identificar CPU com menos aplicações
       |
       v
Associar processo ao CPU escolhido
       |
       v
Executar aplicação Ring 3

Características
Distribuição automática de aplicações Ring 3.
Seleção do CPU com menor quantidade de programas.
Afinidade de processo por núcleo.
Reutilização de posições liberadas.
Escalonamento independente por CPU.
Preservação do contexto durante as trocas de CPU.
Não exige configuração individual das aplicações.

A escolha considera a quantidade de programas associados a cada núcleo, e não o consumo real de CPU.

Um programa aberto permanece associado ao seu núcleo, exceto durante as migrações temporárias necessárias para executar syscalls.

Reutilização dos núcleos

Quando uma aplicação é encerrada, sua posição deixa de ser contabilizada.

O próximo programa pode ocupar o núcleo que ficou com menos aplicações.

Isso permite que a distribuição acompanhe o ciclo de vida dos processos:

Criar → Distribuir → Executar → Fechar → Reutilizar.

2. Arquitetura SMP — Inicialização dos núcleos

A infraestrutura SMP é responsável por identificar, inicializar e coordenar os processadores disponíveis.

A descoberta dos CPUs utiliza as tabelas ACPI/MADT, permitindo identificar a topologia e os controladores APIC.

Componentes implementados
Componente	Implementação
Descoberta de CPUs	ACPI/MADT
Local APIC	Controlador por CPU
I/O APIC	Infraestrutura de interrupções
Inicialização dos APs	INIT-SIPI-SIPI
Trampoline	Transição 16→32→64 bits
GDT	Estrutura individual por CPU
TSS	Um Task State Segment por CPU
Timer	LAPIC Timer independente
IPI	Interrupções entre processadores
EOI	Controle de finalização de interrupções
Escalonador	Afinidade por CPU
Idle	Tarefa independente por CPU
Spinlocks	Sincronização multiprocessador
Inicialização dos Application Processors

O sistema utiliza um trampoline Assembly para inicializar os núcleos secundários.

O processo contempla:

Descoberta dos processadores através do ACPI/MADT.
Inicialização do Local APIC.
Envio do protocolo INIT-SIPI-SIPI.
Transição entre os modos 16, 32 e 64 bits.
Configuração da GDT e da stack de cada núcleo.
Inicialização do TSS individual.
Ativação do timer local.
Entrada no escalonador SMP.

O trampoline é disponibilizado na região de memória 0x6000.

3. Escalonador SMP — Afinidade por CPU

O escalonador foi adaptado para trabalhar com múltiplos núcleos.

A arquitetura utiliza uma lista compartilhada de processos protegida por um lock global, enquanto cada CPU mantém seu próprio contexto de execução.

Organização
Elemento	Responsabilidade
g_current	Processo atualmente executado pelo CPU
g_prev	Referência ao contexto anterior
p->cpu	Núcleo associado ao processo
proc_lock	Sincronização da lista de processos
noutro_cpu()	Proteção contra execução simultânea do mesmo contexto
sched_prev_retire()	Liberação segura de contextos anteriores

Cada CPU possui uma tarefa idle própria, executada quando não existem processos disponíveis para aquele núcleo.

A arquitetura mantém a afinidade dos processos e impede que dois núcleos executem simultaneamente o mesmo contexto.

Política de distribuição

A nova política considera a quantidade de aplicações abertas em cada CPU.

Isso permite uma distribuição mais equilibrada durante a abertura e o encerramento de programas.

É importante observar que essa política não mede diretamente a utilização percentual de cada núcleo.

Um programa com carga elevada e outro praticamente ocioso possuem o mesmo peso na contagem de aplicações.

Segurança na troca de contexto

A pilha do Kernel acompanha o processo durante a migração entre CPUs.

Os registradores preservados pela convenção de chamada e o contexto de interrupção precisam permanecer consistentes durante a troca.

O mecanismo g_prev[] permite adiar a liberação de contextos anteriores até que não estejam mais sendo utilizados por nenhum CPU.

Essa abordagem também protege o encerramento e a reutilização dos processos.

4. Migração transparente de syscalls

Uma característica importante da implementação atual é que o Kernel ainda possui subsistemas que não são totalmente reentrantes.

Entre eles:

FAT32.
Compositor de vídeo.
Drivers de entrada.
Determinadas estruturas compartilhadas do Kernel.

Por esse motivo, as syscalls são atendidas no BSP, o núcleo principal.

Quando uma aplicação executada em um AP solicita uma syscall:

O processo é temporariamente migrado para o BSP.
O BSP recebe a comunicação necessária através de IPI.
A syscall é executada no núcleo principal.
O processo retorna ao núcleo de origem.
Exemplo conceitual
c
proc_mover(p, 0);          // Migra para o BSP

syscall_handler(...);      // Executa a syscall

proc_mover(p, casa);       // Retorna ao CPU original


Essa operação é transparente para as aplicações Ring 3.

O objetivo é permitir paralelismo na execução das aplicações enquanto os subsistemas ainda não preparados para acesso concorrente permanecem protegidos.

Importante: o Kernel utiliza SMP real, mas isso não significa que todos os serviços Ring 0 já sejam totalmente reentrantes.

5. Timer independente por CPU

Cada núcleo possui infraestrutura própria de temporização através do Local APIC Timer.

A configuração atual utiliza:

CPU	Temporizador
BSP	PIT
APs	LAPIC Timer
Frequência dos APs	100 Hz

O timer independente permite que cada núcleo realize suas próprias interrupções de temporização e participe do escalonamento.

A frequência de 100 Hz nos APs foi escolhida para equilibrar a preempção e a contenção no lock global do escalonador.

6. Proteção multiprocessador — Spinlocks

A execução concorrente exige proteção das estruturas compartilhadas.

Foram implementados spinlocks com suporte a irqsave, utilizados nos principais subsistemas do Kernel.

Áreas protegidas
PMM — Physical Memory Manager.
VMM — Virtual Memory Manager.
Heap.
Gerenciador de processos.

A implementação também considera a ordem de aquisição dos locks.

Os locks foram organizados para evitar dependências circulares entre o escalonador, o heap e o gerenciamento de memória.

Locktest — Validação de contenção

O mecanismo de testes verifica o comportamento dos locks com quatro CPUs executando operações concorrentes.

Indicador	Resultado
CPUs	4
Operações	3.584
Páginas duplicadas	0
Carimbos corrompidos	0
Falhas identificadas	0

Os resultados demonstram que as estruturas testadas mantiveram sua integridade durante a contenção multiprocessador.

7. Paralelismo de Kernel — smp_parallel_for

Além da distribuição de aplicações, o sistema possui uma API destinada à execução paralela de cargas de trabalho do Kernel.

A infraestrutura smp_parallel_for permite dividir determinadas operações entre os núcleos disponíveis, utilizando sincronização através de IPI.

Essa funcionalidade complementa o escalonador e oferece uma base para futuras otimizações de operações paralelizáveis.

8. Resultados de desempenho — 1 CPU versus 4 CPUs

Foram realizados testes comparativos para observar os ganhos proporcionados pelo processamento paralelo.

Benchmark SMP
Carga	1 CPU	4 CPUs	Ganho
Cálculo CPU-bound	141 M ciclos	—	3,2× a 4,0×
Preenchimento de memória	—	—	1,6× a 2,3×

Os valores representam resultados observados durante os benchmarks internos do projeto.

O teste de cálculo apresentou ganho de aproximadamente 3,2 a 4 vezes com quatro núcleos.

O teste de preenchimento de memória apresentou ganho menor, devido às limitações de largura de banda e acesso à memória.

Latência de syscalls
Medição	Resultado
Espera de syscall originada em outro núcleo	Aproximadamente 370 mil a 560 mil ciclos na maioria das medições

Essa medição representa o custo observado na comunicação e migração necessária para atender syscalls originadas nos núcleos secundários.

Observação sobre os resultados

Os dois primeiros testes medem trabalho paralelo dentro do Kernel, não o desempenho geral do sistema operacional.

Durante a utilização do desktop, também foi observada uma melhoria perceptível de responsividade, mas essa impressão ainda não representa uma medição formal de desempenho global.

9. Testes de estabilidade — Aplicações simultâneas

A implementação foi submetida a testes com múltiplas aplicações Ring 3 executando simultaneamente.

Cenário validado
Ambiente VirtualBox com quatro CPUs.
Abertura de quatro programas com distribuição entre os núcleos.
Encerramento de uma aplicação.
Reutilização do núcleo liberado.
Abertura de mais de 16 programas simultaneamente.
Fechamento e reabertura repetida de aplicações.
Verificação da distribuição entre os CPUs.
Resultados observados
Teste	Resultado
Quatro programas em quatro CPUs	Validado
Distribuição automática	Validada
Encerramento de aplicação	Validado
Reutilização de posição	Validada
Mais de 16 programas simultâneos	Validado
Fechamento e reabertura	Validado

Os testes confirmaram o funcionamento da nova política de distribuição e a reutilização dos núcleos após o encerramento de aplicações.

10. Decisões de engenharia
Por que escolher o CPU com menos aplicações?

O objetivo é evitar que a distribuição dependa exclusivamente de uma sequência fixa.

Ao considerar a quantidade de programas associados a cada núcleo, o sistema consegue reutilizar os núcleos que possuem menos aplicações abertas.

É uma solução simples e previsível, adequada à evolução atual do escalonador.

Por que as syscalls são executadas no BSP?

O FAT32, o compositor e determinados drivers ainda não são totalmente reentrantes.

A migração bidirecional através de proc_mover() permite manter esses subsistemas protegidos enquanto as aplicações continuam distribuídas pelos APs.

Por que não migrar continuamente os processos?

A afinidade por CPU evita movimentações desnecessárias e preserva a organização dos contextos de execução.

A distribuição considera a quantidade de programas no momento da criação, e não realiza balanceamento contínuo baseado na utilização instantânea dos núcleos.

Por que manter uma lista compartilhada de processos?

A lista única simplifica o gerenciamento global dos processos e permite manter a integridade das estruturas compartilhadas através do lock de sincronização.

A evolução para filas independentes por CPU permanece como uma possibilidade futura.

11. Estrutura de arquivos SMP
Arquivo	Responsabilidade
drivers/smp.c / smp.h	Descoberta e inicialização SMP
drivers/smp_trampoline.asm	Inicialização dos APs
drivers/apic.c / apic.h	Local APIC, I/O APIC, timer, IPI e EOI
drivers/proc.c	Escalonador, afinidade e criação de processos
drivers/smp_sched.c	Troca de contexto e migração de syscalls
drivers/smp_work.c	Paralelização de cargas do Kernel
mem/spinlock.c	Locks e testes de contenção
drivers/interrupts_asm.asm	Stubs ISR e suporte a yield
12. Como testar o SMP

O ambiente de referência utilizado para validação é o VirtualBox com quatro CPUs.

Configuração
Abra as configurações da máquina virtual.
Acesse System → Processor.
Configure quatro CPUs.
Inicialize o sistema utilizando o novo kernel.bin.
Verificação pelo log serial

Procure mensagens de inicialização SMP e confirmação dos núcleos ativos.

Exemplo:

text
[SMP] APs acordados: 3 online: 4

[LOCKTEST] LIMPO — os locks aguentaram contencao real.


Acompanhe também as mensagens de criação de processos e a identificação do CPU associado.

Testes práticos
Abrir diversas aplicações simultaneamente.
Verificar a distribuição entre os núcleos.
Fechar uma aplicação e observar a reutilização do núcleo.
Abrir mais aplicações.
Executar vários jogos ao mesmo tempo.
Fechar e reabrir aplicações repetidamente.
Acompanhar o log serial.
Verificar os resultados do Locktest.
13. Próximos passos do SMP

A infraestrutura SMP estabelece uma base para novas evoluções.

Entre os próximos objetivos estão:

Inicialização de múltiplos núcleos.
Distribuição de aplicações Ring 3.
Afinidade por CPU.
Seleção do núcleo com menos aplicações.
Reutilização de posições após encerramento.
Migração de syscalls para o BSP.
Medir o uso real de cada núcleo e considerar essa carga na distribuição.
Migrar processos em execução para equilibrar os núcleos.
Tornar o FAT32 totalmente reentrante.
Evoluir a reentrância do compositor gráfico.
Preparar os drivers de entrada para acesso concorrente.
Reduzir a necessidade de migração de syscalls para o BSP.
Implementar Work-Stealing.
Criar filas de execução independentes por CPU.
Reduzir a dependência do lock global do escalonador.
Disponibilizar afinidade configurável por aplicação.
Expandir o suporte para mais de quatro CPUs.
Resultado arquitetural SMP

O LBF-OS64 BITS passa a contar com:

SMP real.
Descoberta automática de CPUs via ACPI/MADT.
Inicialização dos Application Processors.
Local APIC por núcleo.
TSS independente por CPU.
Timer independente nos APs.
Escalonamento com afinidade.
Distribuição automática de aplicações Ring 3.
Seleção do CPU com menos aplicações.
Reutilização automática de núcleos.
Migração transparente de syscalls.
Spinlocks multiprocessador.
Execução paralela de cargas do Kernel.
Validação com quatro CPUs.

O LBF-OS64 BITS evolui de uma distribuição Round-Robin fixa para uma distribuição automática baseada na quantidade de aplicações associadas a cada núcleo.

🏗️ Arquitetura geral do LBF-OS64 BITS

Uma das características fundamentais do projeto é a separação entre o Kernel e o ambiente de execução das aplicações.

A arquitetura foi organizada para permitir que o Kernel funcione independentemente do Explorer, mantendo os serviços fundamentais disponíveis mesmo sem o ambiente gráfico.

🔵 Ring 0 — Kernel

O Kernel é responsável pelo gerenciamento dos recursos fundamentais do computador.

Entre suas responsabilidades estão:

Inicialização do sistema.
Gerenciamento de memória.
Gerenciamento de processos.
Escalonamento SMP.
Interrupções e exceções.
Syscalls.
Drivers de hardware.
Controladores de armazenamento.
Sistema de arquivos FAT32.
Infraestrutura USB EHCI.
Infraestrutura Intel HDA.
Comunicação com dispositivos.
Gerenciamento de recursos do sistema.

O Kernel é compilado como um componente independente (kernel.bin).

🟢 Ring 3 — Aplicações

As aplicações são executadas em espaço de usuário, utilizando os recursos disponibilizados pelo Kernel através de interfaces próprias.

Entre elas estão:

Explorer.
Gerenciador de Arquivos.
Terminal Gráfico.
Ferramentas administrativas.
Aplicações multimídia.
Jogos.
Ferramentas de desenvolvimento.
Aplicações de banco de dados.

As aplicações nativas utilizam executáveis ELF64 e a infraestrutura de execução do sistema.

Com o SMP, as aplicações Ring 3 podem ser distribuídas automaticamente entre os núcleos disponíveis.

🔴 Runtime 7.9 — Ambiente de execução

O Runtime disponibiliza a infraestrutura necessária para o desenvolvimento e a execução de aplicações nativas.

Entre seus objetivos estão:

Abstração das chamadas de sistema.
Reutilização de funções.
Manipulação de strings.
Conversão de tipos.
Componentes gráficos.
Comunicação entre aplicações.
Integração com o IPC compartilhado.
Infraestrutura para desenvolvimento de softwares.
🧩 SDK 7.8 — Desenvolvimento de aplicações

O SDK disponibiliza ferramentas, bibliotecas e componentes para a construção de aplicações nativas.

Entre os elementos da arquitetura de componentes estão:

TForm.
TEdit.
TButton.
TLabel.
TPanel.
TreeView.
Componentes de navegação.
Controles especializados.
Componentes gráficos personalizados.

O desenvolvedor pode criar seus próprios componentes e integrá-los ao Runtime e ao SDK.

🔄 IPC — Comunicação entre aplicações e Explorer

IPC v4.3 • Integrado ao Kernel 5.0 / Runtime 7.9

O IPC (Inter-Process Communication) é uma parte fundamental da comunicação entre as aplicações Ring 3 e o ambiente gráfico do LBF-OS64 BITS.

A implementação utiliza uma região de memória compartilhada para disponibilizar informações das janelas e permitir a comunicação entre as aplicações e o Explorer.

Endereçamento
Região	Endereço
IPC Window List	0x4000
IPC Control	0x5000

A tabela compartilhada possui 32 slots de janela.

Cada slot utiliza uma estrutura AppWindowInfo com 128 bytes.

Capacidade da estrutura
Elemento	Quantidade
Slots de janela	32
Tamanho de cada slot	128 bytes
Tabela de janelas	4.096 bytes
Área de controle	48 bytes
Total	4.144 bytes

Cálculo:

text
32 × 128 + 48 = 4.144 bytes

Utilização dos 32 slots

A implementação IPC v4.3 liberou os slots 0 a 4, anteriormente reservados para uso do sistema.

Agora todos os 32 slots podem ser utilizados pelas aplicações.

Situação	Slots disponíveis
Implementação anterior	27
Implementação atual	32
Ganho	5 slots

O Explorer percorre toda a faixa de slots, reconhecendo também as aplicações que ocupam as posições inicialmente reservadas.

Estrutura AppWindowInfo

A estrutura possui 128 bytes.

Os campos relacionados ao Teclado Virtual foram incorporados à própria estrutura compartilhada.

Elemento	Offset
Estrutura original	0..119
fila_teclado_virtual	120..123
tem_evento_teclado	124..127
Tamanho total	128 bytes

A verificação estrutural utiliza:

c
_Static_assert(
    sizeof(AppWindowInfo) == 128,
    "AppWindowInfo size mismatch"
);


Essa verificação evita incompatibilidades no tamanho da estrutura durante a compilação.

A implementação também atualizou a limpeza dos slots e o gerenciamento dos eventos do Teclado Virtual, evitando que dados de aplicações anteriores sejam reutilizados indevidamente.

Regra de implementação

Aplicações que percorrem a tabela compartilhada devem utilizar:

c
for (int s = IPC_SLOT_APP_MIN;
     s < MAX_EXTERNAL_APPS;
     s++)
{
    /* Processamento do slot */
}


A estrutura IPC mantém contratos explícitos entre as aplicações e o Explorer.

💾 Gerenciamento de memória e armazenamento
Memory — Gerenciamento de memória

O subsistema de memória é responsável pela administração dos recursos utilizados pelo Kernel e pelas aplicações.

Entre os recursos estão:

Gerenciamento de memória física.
PMM — Physical Memory Manager.
VMM — Virtual Memory Manager.
Heap do Kernel.
Paginação.
Mapeamento de memória.
Separação entre Ring 0 e Ring 3.
Crescimento dinâmico da pilha das aplicações.
Integração com o carregamento de executáveis.
Diagnóstico e monitoramento.

A arquitetura também possui mecanismos de sincronização multiprocessador para proteger as estruturas compartilhadas de memória.

FAT32 — Sistema de arquivos

O LBF-OS64 BITS possui implementação própria do sistema de arquivos FAT32.

A infraestrutura permite acessar arquivos e diretórios nas unidades disponibilizadas pelo sistema.

Recursos documentados:

Navegação por diretórios.
Leitura e escrita de arquivos.
Criação e remoção de arquivos.
Gerenciamento de diretórios.
Acesso a múltiplas unidades.
Contexto de navegação por processo.
Sincronização por volume.
Contexto individual por processo

Cada aplicação possui seu próprio contexto de navegação, incluindo unidade ativa e diretório atual.

Isso permite que diferentes aplicações trabalhem com unidades e diretórios distintos.

Sincronização

O sistema utiliza mecanismos de sincronização para proteger estruturas compartilhadas durante as operações de armazenamento.

O FAT32 ainda não é totalmente reentrante entre CPUs. Por esse motivo, suas operações são atendidas através da infraestrutura de syscalls no BSP.

Storage — Subsistema unificado

O subsistema Storage centraliza o acesso às unidades de armazenamento.

Na evolução documentada anteriormente, foi implementado um cache de leitura antecipada de 128 KB por unidade.

Características dessa implementação:

Cache independente por unidade.
Leitura antecipada de 128 KB.
Aproveitamento dos dados já carregados.
Redução de operações físicas repetidas.
Integração com FAT32.
Invalidação do cache após operações de escrita.

A arquitetura também utiliza mecanismos de espera cooperativa nas operações de leitura AHCI.

🔌 USB 2.0 EHCI — Múltiplas unidades

O LBF-OS64 BITS possui infraestrutura própria para comunicação com controladores USB 2.0 EHCI.

Recursos
Controlador USB EHCI.
Reconhecimento de dispositivos de armazenamento.
Suporte a múltiplas unidades.
Integração com FAT32.
Integração com Storage.
Acesso pelo Gerenciador de Arquivos.
Acesso pelo Terminal Gráfico.
Operações entre unidades distintas.
Cópia e transferência de arquivos.
💽 Gerenciador DSG — Unidades de discos

O Gerenciador DSG é a ferramenta dedicada ao gerenciamento das unidades de discos disponibilizadas pelo sistema.

Sua função é complementar o Gerenciador de Arquivos, oferecendo uma interface específica para trabalhar com os dispositivos de armazenamento reconhecidos pelo LBF-OS64 BITS.

🖥️ Explorer — Ambiente gráfico

O Explorer é o ambiente gráfico central do LBF-OS64 BITS.

Ele gerencia a experiência visual do sistema e permite acessar aplicações, ferramentas, jogos e recursos administrativos.

Sua arquitetura contempla:

Gerenciamento de janelas.
Controle de foco.
Minimização.
Maximização.
Restauração.
Taskbar.
Menu Iniciar.
Submenu de jogos.
Faixa lateral.
Gerenciamento de aplicações externas.
Redraw seletivo.
Fundo pré-renderizado.
Reinicialização.
Desligamento com confirmação.
Composição das janelas utilizando a infraestrutura IPC.

O Explorer é uma aplicação do Ring 3, não o próprio Kernel.

🎵 Multimídia — Intel HDA, WavPlay, AudPlay e VidPlay

O LBF-OS64 BITS possui infraestrutura multimídia integrada à sua arquitetura.

🔊 Intel High Definition Audio

O Intel HDA é o subsistema de áudio integrado ao Kernel.

Sua implementação contempla:

Detecção e integração PCI.
Comunicação com controladores HDA.
CORB e RIRB.
Comunicação com codecs.
Configuração de áudio.
Gerenciamento de DMA.
Buffers de áudio.
Reprodução contínua.
Integração com aplicações Ring 3.

A infraestrutura de áudio trabalha com formato de saída de referência:

48.000 Hz • Stereo • 16 bits

🎧 WavPlay — Reprodutor de áudio

O WavPlay é uma aplicação nativa de reprodução de arquivos WAV.

Formatos documentados
Característica	Suporte
Container	RIFF/WAVE
PCM	8 bits
PCM	16 bits
PCM	24 bits
PCM	32 bits
IEEE Float	32 bits
Canais	Mono
Canais	Stereo
Canais	Multicanal
Sample Rate	4.000 a 192.000 Hz
Recursos
Pré-carga do arquivo em memória.
Barra de progresso.
Controle de velocidade.
Controle de volume.
Balanço entre canais.
Visualização de forma de onda.
Navegação pela reprodução.
Seek por clique.
Medidor de nível.
Detecção de clipping.
Espectro de áudio em 16 bandas.
Modo Benchmark.
Painel de diagnóstico.

O formato de saída utilizado na infraestrutura Intel HDA é fixo em 48 kHz, estéreo e 16 bits.

🎼 AudPlay

O AudPlay integra o conjunto de aplicações nativas de áudio do LBF-OS64 BITS.

🎬 VidPlay

O VidPlay integra a infraestrutura de aplicações multimídia do sistema, ampliando o conjunto de softwares voltados à reprodução audiovisual.

🗄️ Database — Sistema de banco de dados

O LBF-OS64 BITS possui um conjunto próprio de ferramentas para criação, gerenciamento e manutenção de bancos de dados.

O ambiente Runtime_Banco reúne aplicações integradas ao Explorer através do BancoHub.

Aplicações disponíveis

BancoHub.elf — Gerenciador central

Centraliza o acesso às ferramentas de gerenciamento de banco de dados.

Studio.elf — Criação e gerenciamento

Criar bancos de dados.
Criar tabelas.
Definir campos.
Configurar tipos de dados.
Definir chaves primárias.
Criar registros.

Agenda.elf — Aplicação de testes

Utilizada para testar gravação, leitura e utilização de registros.

Alter.elf — Alteração de estruturas

Renomear campos.
Alterar tipos.
Redimensionar campos.
Excluir campos.
Adicionar campos.

Backup.elf — Backup e restauração

Permite criar cópias de segurança e restaurar bancos de dados.

Recover.elf — Diagnóstico e recuperação

Ferramenta voltada à verificação de estruturas e identificação de inconsistências.

🎮 Games — Jogos nativos

Os jogos são parte importante do desenvolvimento do LBF-OS64 BITS.

Além de proporcionar entretenimento, funcionam como aplicações reais para exercitar e validar diferentes subsistemas do sistema operacional.

Jogos da plataforma

1. Mario

Jogo de plataforma com fases temáticas, cenários variados, obstáculos e elementos interativos.

2. Arkanoid

Jogo de quebra de blocos com oito fases temáticas, diferentes formações e desafios.

3. Space Invaders

Jogo de combate espacial com oito fases, inimigos, disparos e power-ups.

4. Top Gear

Jogo de corrida com:

Dez carros participantes.
Um jogador e nove concorrentes.
Três voltas por pista.
Sistema de nitro.
Quatro marchas.
Oito pistas temáticas.
Cenários de sol, deserto, neve, chuva e noite.

5. Snake

Jogo da cobrinha com:

Oito mapas procedurais.
Diferentes tipos de alimentos.
Power-ups.
Movimento interpolado.
Recordes persistentes.

6. Bomberman

Jogo de estratégia com:

Explosões em cadeia.
Power-ups.
Inteligência artificial.
Porta escondida.
Movimento contínuo.
Recordes persistentes.
Projetos de jogos LBF
LBF-Creft — exploração, mineração e construção em um mundo 2D de blocos.
LBF River Raid — jogo de combate aéreo vertical com inimigos, mísseis, obstáculos e oito fases.

Os jogos também representam aplicações reais para testar o comportamento do sistema com múltiplos programas executando em núcleos diferentes.

🧰 Ferramentas e aplicações nativas

O LBF-OS64 BITS possui aplicações desenvolvidas para administração, produtividade, monitoramento, diagnóstico e desenvolvimento.

Gerenciamento do sistema
Explorer.
Gerenciador de Arquivos.
Gerenciador de Dispositivos.
Gerenciador de Tarefas.
Gerenciador DSG.
Terminal Gráfico.
Diagnóstico e monitoramento
MemInfo
Memória total.
Memória utilizada.
Memória livre.
Histórico de consumo.
Gráficos e registros.
ScanDisk
Inventário de arquivos.
Testes de leitura.
Verificação de bancos de dados.
Identificação de estruturas órfãs.
Testes de escrita.
Exportação de relatórios.
TimeLab
Análise de jitter.
Frequência do timer.
Testes de precisão do sys_sleep.
Medições de temporização.
Exportação de resultados.
UART Lab
Transmissão TX.
Recepção RX.
Configuração de Baud Rate.
Monitoramento de portas seriais.
Heap Manager
Consulta read-only.
Integração com SYS_HEAP_INFO.
Inspeção de informações de memória.
Produtividade
Editor de Texto.
Paint.
WordPad.
Excel Planilhas.
Agenda.
Teclado Virtual.
Calculadora.
WavPlay.
Desenvolvimento
SDK 7.8.
Studio de Games.
Studio de Banco de Dados.
Runtime_Banco.
📊 Desempenho e evolução técnica

Uma das melhorias importantes documentadas durante a evolução do LBF-OS64 BITS ocorreu no subsistema de armazenamento.

Durante o desenvolvimento do WavPlay, foram identificados gargalos nas operações prolongadas de leitura de arquivos.

A investigação levou à revisão de diferentes partes da infraestrutura:

Esperas do controlador AHCI.
Concorrência no FAT32.
Gerenciamento de contexto por processo.
Locks por volume.
Cache de leitura antecipada.
Excesso de operações de diagnóstico visual.
Resultado observado durante os testes
Implementação	Tempo de carregamento
Implementação anterior	Aproximadamente 8 minutos
Etapa intermediária	Aproximadamente 12 segundos
Kernel 4.7	Menos de 1 segundo

8 MINUTOS → 12 SEGUNDOS → MENOS DE 1 SEGUNDO

A redução foi observada durante o carregamento de um arquivo WAV de aproximadamente 4 MB.

Além da melhoria no tempo de carregamento, os testes demonstraram maior responsividade durante operações prolongadas de leitura:

Explorer continua funcionando.
Mouse permanece responsivo.
Interface gráfica continua disponível.
Outros processos recebem tempo de CPU.
Operações de armazenamento não precisam monopolizar toda a execução.

Esses números representam resultados observados durante o desenvolvimento, podendo variar conforme hardware, dispositivo e condições de execução.

🧪 Filosofia de desenvolvimento

O LBF-OS64 BITS segue uma filosofia de desenvolvimento baseada em funcionamento, simplicidade, modularidade e evolução contínua.

Cada aplicação também representa uma oportunidade de testar e aperfeiçoar o sistema operacional.

Aplicação	Subsistema exercitado
MemInfo	Gerenciamento de memória
ScanDisk	Sistema de arquivos e armazenamento
TimeLab	Temporização
UART Lab	Comunicação serial
WavPlay	Áudio e armazenamento
Explorer	Gerenciamento gráfico e IPC
Gerenciador de Arquivos	FAT32 e Storage
Jogos	Gráficos, teclado, memória e temporização
Database	Estruturas e operações de dados
SMP	Processamento paralelo e escalonamento

O desenvolvimento segue um ciclo:

Implementar um recurso.
Testar em ambiente real de execução.
Identificar problemas.
Investigar as causas.
Corrigir a arquitetura.
Medir os resultados.
Documentar a evolução.

O objetivo é evitar soluções improvisadas e priorizar a compreensão técnica dos problemas antes da implementação.

🛠️ Ambiente de desenvolvimento

O desenvolvimento do LBF-OS64 BITS utiliza ferramentas tradicionais de programação de baixo nível.

Linguagens
C.
Assembly x86-64.
Ferramentas
GCC.
NASM.
Linker ELF.
VirtualBox.
Tecnologias
Arquitetura x86-64.
Executáveis ELF64.
Kernel próprio.
Syscalls.
Ring 0 e Ring 3.
SMP.
ACPI/MADT.
Local APIC.
I/O APIC.
Spinlocks.
Drivers nativos.
Runtime próprio.
SDK próprio.
IPC compartilhado.

As aplicações são desenvolvidas para utilizar diretamente as interfaces e os recursos disponibilizados pelo LBF-OS64 BITS.

📦 Identificação técnica
Característica	Informação
Projeto	LBF-OS64 BITS
Kernel	5.0
Runtime	7.9
SDK	7.8
Arquitetura	x86-64
Linguagens	C e Assembly
Executáveis	ELF64
Execução	Ring 0 / Ring 3
SMP	Multiprocessamento simétrico
CPUs validados	4
Escalonador	Afinidade por CPU
Distribuição Ring 3	CPU com menos aplicações
Syscalls	Migração para BSP
Descoberta de CPUs	ACPI/MADT
Controladores	Local APIC / I/O APIC
Sincronização	Spinlocks
Paralelismo de Kernel	smp_parallel_for
IPC	Estrutura compartilhada v4.3
IPC Slots	32
AppWindowInfo	128 bytes
IPC Window List	0x4000
IPC Control	0x5000
Sistema de arquivos	FAT32
Armazenamento	AHCI / SATA
USB	EHCI / USB 2.0
Áudio	Intel HDA
Ambiente gráfico	Explorer
Multimídia	WavPlay / AudPlay / VidPlay
🔭 Próximos passos

O LBF-OS64 BITS continua em desenvolvimento.

A evolução da plataforma busca ampliar os recursos existentes, melhorar a infraestrutura e permitir a criação de aplicações cada vez mais completas.

Entre as áreas de evolução estão:

Continuidade do desenvolvimento do Kernel.
Melhorias no gerenciamento de memória.
Evolução do sistema de arquivos.
Aperfeiçoamento do armazenamento.
Expansão do suporte USB.
Evolução da comunicação IPC.
Reentrância dos subsistemas do Kernel.
Novos componentes para o Runtime.
Expansão do SDK.
Novos componentes gráficos.
Evolução das ferramentas de diagnóstico.
Ampliação das aplicações multimídia.
Desenvolvimento de novos jogos.
Novas ferramentas de produtividade.
Expansão do ambiente de banco de dados.
Evolução do escalonador SMP.
Suporte a mais núcleos físicos.
Work-Stealing e filas independentes por CPU.

A prioridade continua sendo construir uma arquitetura funcional, organizada e sustentável.

🤝 Contribuição e colaboração

O LBF-OS64 BITS é um projeto de desenvolvimento independente e aberto à participação de pessoas interessadas em sistemas operacionais, programação, arquitetura de computadores e desenvolvimento de software.

Contribuições são bem-vindas!

Você pode participar:

Testando o sistema operacional.
Investigando problemas.
Desenvolvendo drivers.
Criando aplicações nativas.
Desenvolvendo jogos.
Criando componentes para o SDK.
Melhorando a documentação.
Sugerindo recursos.
Compartilhando conhecimentos.

Se encontrar algum problema, abra uma Issue no GitHub descrevendo o comportamento observado e, sempre que possível, os passos necessários para reproduzi-lo.

A colaboração é parte importante da evolução do projeto.

📥 Repositório e código-fonte

O código-fonte do LBF-OS64 BITS está disponível no GitHub.

Repositório:

https://github.com/Getulio-Franco/LBF-OS64-BITS-Kernel_5.0_Runtime_7.9

Acesse o repositório para consultar os arquivos, acompanhar as atualizações e conhecer a evolução do projeto.

📜 Considerações finais

O LBF-OS64 BITS representa uma jornada de desenvolvimento independente, envolvendo arquitetura de computadores, programação em baixo nível, drivers, gerenciamento de memória, armazenamento, comunicação entre processos, interfaces gráficas, componentes, multimídia, jogos e ferramentas próprias.

A chegada do Kernel 5.0 representa uma evolução importante: o sistema passa a distribuir automaticamente suas aplicações Ring 3 entre os núcleos disponíveis, utilizando uma política de seleção baseada na quantidade de aplicações associadas a cada CPU.

Essa melhoria amplia a utilização do processamento paralelo e estabelece uma nova etapa na evolução do escalonador SMP.

Não se trata apenas de criar um Kernel que inicializa um computador.

Trata-se de construir um sistema operacional completo, com seus próprios serviços, aplicações, ferramentas, multiprocessamento real e um ambiente de desenvolvimento capaz de dar origem a novos softwares.

Um projeto construído com conhecimento, persistência, experimentação e evolução contínua.

<p align="center">
<strong>LBF-OS64 BITS</strong>
</p>

<p align="center">
Um sistema operacional construído do zero.
</p>

<p align="center">
Kernel 5.0 • Runtime 7.9 • SDK 7.8
</p>

<p align="center">
SMP REAL • MULTI-CORE • ACPI/MADT • APIC
</p>

<p align="center">
MEMORY • FAT32 • STORAGE • AHCI • USB EHCI
</p>

<p align="center">
IPC • EXPLORER • DSG • GAMES • DATABASE
</p>

<p align="center">
INTEL HDA • WAVPLAY • AUDPLAY • VIDPLAY
</p>

<p align="center">
<strong>PELO POVO, PARA O POVO E COM O POVO!</strong>
</p>

<p align="center">
🚀 Tecnologia própria. Conhecimento compartilhado. Evolução contínua.
</p>
