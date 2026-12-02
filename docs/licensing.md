# Licenciamento, Separação Documental e Termos / Licensing & Scope — Concrete Mix Designer

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details open>
<summary>Clique para expandir / recolher o documento de licenciamento em português</summary><br>

# Concrete Mix Designer — Licenciamento, Termos de Código Aberto e Escopo de Distribuição

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  
**Licença do Código-Fonte:** GNU Affero General Public License v3 (`AGPL-3.0-only`)  
**Autor e Detentor dos Direitos Autorais:** Fernando Nillsson Cidade  

---

## 1. Visão Geral da Estrutura de Licenciamento (Código vs. Documentação vs. Binário da Store)

O **Concrete Mix Designer** (*Módulo de Dosagem de Concreto*) combina uma licença de código aberto copyleft forte para o código-fonte, reserva de direitos autorais para documentação/marca originais e termos próprios para o pacote oficial gratuito distribuído na Microsoft Store:

| Componente | Regime / Licença | Regras e Usos Aplicáveis |
|---|---|---|
| **Código-Fonte (Repositório Completo)** | [GNU AGPLv3 (`AGPL-3.0-only`)](../LICENSE) | Liberdade plena para consultar, estudar, modificar, clonar, compilar, redistribuir e inclusive comercializar obras originais ou derivadas pelo código-fonte sob o copyleft forte da AGPLv3 (Seções 4–7 e 13). |
| **Documentação Original, Textos Institucionais e Marca (`source/assets/`, `docs/`, `README.md`, `MANUAL.md`, ícones)** | **Todos os Direitos Reservados** ([COPYRIGHT](../source/assets/COPYRIGHT/AVISO%20DE%20COPYRIGHT%20E%20MARCAS_pt_BR.txt)) | Titularidade reservada a Fernando Nillsson Cidade. Forks e redistribuições derivadas devem criar sua própria documentação, EULA, Política de Privacidade e identidade visual, sem apropriação da marca não registrada **Concrete Mix Designer™** ou de textos institucionais do autor. |
| **Binários Compilados por Terceiros (via Código-Fonte)** | GNU AGPLv3 (`AGPL-3.0-only`) | Compilação neutra garantida no CMake (sem exigir os ativos/ícones reservados do autor), sob integral responsabilidade de quem compila/redistribui, cumprindo a AGPLv3. |
| **Binário Oficial Gratuito na Microsoft Store (MSIX)** | [EULA Oficial](../source/assets/EULA/EULA_pt_BR.txt) + [CLC](../source/assets/CLC/CLC_pt_BR.txt) + SALT | Distribuição **100% gratuita** oficial pelo autor (`9PB3M1HPF8M4`). Veda revenda paga ou apropriação de marca por terceiros; preserva integralmente a exceção **LGPLv3 §4(d)(0)** para depuração/relinkagem de Qt 6 e direitos imperativos consumeristas. |
| **Bibliotecas de Terceiros (Qt 6.12.0, SQLite 3, Runtimes C++)** | GNU LGPL v3 / Domínio Público / GPLv3 Runtime Exception | Gráficos implementados em QPainter puro (sem `Qt6Charts`/GPLv3-only). Cumprem integralmente atribuição upstream em [`source/assets/NOTICES/`](../source/assets/NOTICES/NOTICE_pt_BR.txt) e [`source/assets/LICENSES/`](../source/assets/LICENSES/). |
| **Contribuições Externas (PRs)** | [CLA + DCO](CLA.md#ptbr) | Preserva a autoria do colaborador enquanto permite distribuição conjunta sob `AGPL-3.0-only` e EULA gratuito da Store. |

---

## 2. Direitos de Código Aberto (GNU AGPLv3)

Todo o código-fonte do Concrete Mix Designer — abrangendo o núcleo analítico em C++23 (`ConcreteStandards`, `AggregateOptimizer`, `MortarContentOptimizer`, `RegressionEngine`, `MixDesignCalculator`, `ProjectData`, `NormativeDatabase`), os diagramas IPT em Qt 6.12.0 (`QuadChartWidget`, `IptUnifiedDiagramWidget`), a CLI `concrete-mix-designer-cli.exe`, os catálogos `.ts`/`.qm`, as suítes modulares de testes automatizados (`tests/`) e os presets do CMake — está licenciado sob a **GNU Affero General Public License v3 (AGPLv3)**:

```text
Concrete Mix Designer — IPT/EPUSP Experimental Concrete Mix Design Suite
Copyright (c) 2025-2026 Fernando Nillsson Cidade

Este programa é um software livre: você pode redistribuí-lo e/ou modificá-lo sob os termos da GNU Affero General Public License conforme publicada pela Free Software Foundation, seja a versão 3 da Licença, ou (a seu critério) qualquer versão posterior.

Este programa é distribuído na esperança de que seja útil, mas SEM QUALQUER GARANTIA; sem mesmo a garantia implícita de COMERCIALIZAÇÃO ou ADEQUAÇÃO A UM DETERMINADO FIM. Veja a GNU Affero General Public License para mais detalhes.

Você deve ter recebido uma cópia da GNU Affero General Public License junto com este programa. Se não, veja em: <https://www.gnu.org/licenses/>.
```

---

## 3. Separação de Direitos: Documentação Original, Marca e Identidade Institucional

A documentação original (`README.md`, `MANUAL.md`, guias em `docs/` exceto `LICENSE` e termos aplicáveis) e os documentos institucionais e regulatórios mantidos em `source/assets/` (`ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `MANUAL`, `NOTICES`, `PRIVACY_POLICY` e `RELEASE`), bem como ícones e logotipos originais, seguem regime jurídico distinto do código-fonte:

1. **Finalidade e Reserva Autoral:** Esses documentos foram elaborados por Fernando Nillsson Cidade para identificar o projeto oficial e atender às diretrizes de conformidade, privacidade e responsabilidade técnica da distribuição gratuita na **Microsoft Store**. A titularidade autoral desses textos originais e da marca não registrada **Concrete Mix Designer™** permanece **reservada ao autor**.
2. **Obrigação para Forks e Redistribuições Derivadas:** Qualquer desenvolvedor que modificar ou redistribuir o software a partir do código-fonte sob GNU AGPLv3 deve **redigir e manter sua própria documentação, seu próprio EULA, sua própria Política de Privacidade e sua própria identidade visual**, sem reproduzir os textos institucionais vinculados ao nome de Fernando Nillsson Cidade ou sugerir endosso oficial (GNU AGPLv3 Seções 7(c) e 7(e)).
3. **Compilação Neutra Sem Ativos Reservados:** O `CMakeLists.txt` e o `SobreDialog` incluem fallbacks neutros para que compilações derivadas em forks funcionem integralmente mesmo sem os ativos institucionais ou ícones originais em `source/assets/`.
4. **Consulta Direta no Aplicativo:** Os usuários podem ler diretamente dentro da interface gráfica (`Ajuda > Sobre o Módulo de Dosagem de Concreto`) as abas dedicadas de **Licença (`EULA`)**, **CLC / Licenciamento**, **Copyright**, **Avisos**, **Privacidade** e todas as **10 licenças completas** de software livre e terceiros via seletor na aba **Licenças Completas**.

---

## 4. Fronteira com o Binário Oficial Gratuito da Microsoft Store

1. **Compilações Independentes a partir do Código-Fonte (`AGPL-3.0-only`):** Qualquer usuário, universidade ou empresa pode clonar o repositório, inspecionar cada equação e rotina de cálculo, compilar (via **MSVC 14.52 x64** ou **MinGW-w64 GCC 15.1.0** no Windows 10/11), modificar e redistribuir obras originais ou derivadas (inclusive comercialmente), devendo disponibilizar o código-fonte correspondente sob GNU AGPLv3 e substituir a documentação e marcas reservadas do autor (`"Concrete Mix Designer™"`, `"Módulo de Dosagem de Concreto"`).
2. **Pacote Binário Oficial da Microsoft Store (`EULA` + `CLC`):** O pacote empacotado, assinado digitalmente e publicado pelo autor na loja oficial (`9PB3M1HPF8M4`) é **100% gratuito** (sem cobrança, assinatura ou plano pago) sob o [EULA Oficial](../source/assets/EULA/EULA_pt_BR.txt) e as [Cláusulas de Limitação de Responsabilidade — CLC](../source/assets/CLC/CLC_pt_BR.txt), em harmonia com os Termos de Licença Padrão para Aplicativos da Microsoft Store (SALT). Terceiros não têm autorização para revender comercialmente esse pacote binário oficial assinado.
3. **Garantia de Substituição LGPLv3 (Seções 4 e 4(d)(0)):** Em estrita observância à GNU LGPL v3.0, as bibliotecas Qt 6.12.0 (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, `Qt6Sql.dll`, `Qt6OpenGL.dll`, `Qt6OpenGLWidgets.dll`) são vinculadas dinamicamente (sem `Qt6Charts.dll`), preservando integralmente o direito garantido pela LGPLv3 Seção 4(d)(0) de depurar, modificar ou relinkar versões compatíveis.

---

## 5. Checklist de Conformidade e Submissão Microsoft Store (MSIX / Partner Center)

Este checklist resume o mapeamento documental exigido pelas diretrizes oficiais da Microsoft para aplicativos MSIX (**Create App Submission**, **Support Info**, **Privacy Statement** e **Microsoft Store Policies v7.20**):

| Item do Partner Center | Status Documental / Referência no Repositório | Observação Operacional |
|---|---|---|
| **Categoria (Obrigatório)** | Sugerido: *Utilitários e ferramentas* / *Educação* (Subcategoria Engenharia/Científico) | Configurar na seção *Propriedades*. |
| **URL da Política de Privacidade (Obrigatório para Desktop Bridge / `runFullTrust`)** | [`docs/privacy-policy.md`](privacy-policy.md#ptbr) e [`source/assets/PRIVACY_POLICY/Privacy_Policy_pt_BR.txt`](../source/assets/PRIVACY_POLICY/Privacy_Policy_pt_BR.txt) | Apps Win32/`runFullTrust` exigem política de privacidade (Política 10.5.1). **A Microsoft não fornece política padrão e não cobre este app sob a Privacy Statement da Microsoft.** |
| **Site (Recomendado)** | `https://github.com/fernandoncidade/Concrete_Mix_Designer_cpp` | Deve apontar para o site próprio do desenvolvedor — nunca para a listagem da Store. |
| **Suporte ao Cliente (Recomendado)** | `linceu_lighthouse@outlook.com` / GitHub Issues | **A Microsoft não presta suporte ao cliente para este aplicativo**; o autor (desenvolvedor individual) oferece suporte voluntário best-effort. |
| **Telefone e Endereço** | Desenvolvedor individual (`Fernando Nillsson Cidade`) | Obrigatório apenas para contas comerciais/corporativas que ofertam produtos na França; opcional para contas individuais. |
| **Capacidades Restritas (`runFullTrust`)** | Declarada em [`library/AppxManifest.xml`](../library/AppxManifest.xml) | Identidade `fernandoncidade.ConcreteMixDesigner`, aliases `concretemixdesign.exe` e `concrete-mix-designer-cli.exe`, operando 100% offline. Justificativa pronta abaixo. |
| **Desinstalação Limpa (Política 10.2.7)** | Declarada em `README.md`, `privacy-policy.md` e `EULA` | Remoção limpa via Configurações do Windows / Menu Iniciar sem serviços em segundo plano. |
| **Listagens da Store (`pt-BR` e `en-US`)** | Diretórios [`images/interfaces/pt_BR/`](../images/interfaces/pt_BR) e [`images/interfaces/en_US/`](../images/interfaces/en_US) | Fornecer descrição precisa (Política 10.1), 12 capturas reais por idioma já organizadas e logotipos MSIX. |
| **Palavras-chave / Termos de Busca** | Máximo **7 termos** exclusivos por idioma | Sem termos de preço e sem nomes de terceiros (Política 10.1.3). |

### Textos Prontos para Preenchimento no Partner Center

- **Justificativa para Capacidade Restrita (`runFullTrust` — Opções de Envio / Notas para Certificação):**
  > *Concrete Mix Designer is a native Win32 C++23 / Qt 6.12.0 desktop Civil Engineering application using an embedded in-memory SQLite 3 database (:memory:) and standard Windows file Open/Save dialogs so users can save local `.cmdproj` studies and `.pdf`/`.html`/`.md`/`.png` technical mix-design reports and diagrams. It operates 100% offline with zero background services, zero drivers, and zero telemetry.*

- **Direitos Autorais e Marcas (`pt-BR`, máx. 200 caracteres):**
  > `© 2025-2026 Fernando Nillsson Cidade. Código sob GNU AGPLv3; docs/marca reservados; binário gratuito Microsoft Store sob EULA/CLC. Qt 6 (LGPLv3) e SQLite.` *(156 caracteres)*

- **Sugestão de Palavras-chave (`pt-BR`, até 7 termos — Política 10.1.3):**
  `Dosagem de Concreto`, `IPT EPUSP`, `ABNT NBR`, `Engenharia Civil`, `Diagrama IPT`, `Traço Concreto`, `Tecnologia Concreto`

---

## 6. Escopo Auxiliar Gratuito, Limitações de Maturidade e Isenção Legal ("AS IS")

1. **Uso Livre como Ferramenta Auxiliar:** Por se tratar de um aplicativo gratuito, o usuário pode utilizar o **Concrete Mix Designer** conforme lhe convir como **ferramenta computacional auxiliar** (para estudo acadêmico, ensino universitário, pesquisa teórica e comparação de resultados), e **não como ferramenta definitiva ou final**.
2. **Imaturidade para Produção e Conferência Obrigatória:** Este aplicativo **ainda não está maduro o suficiente para ser levado para produção ou uso profissional definitivo**, pois, devido às suas limitações, falhas humanas e eventuais erros no desenvolvimento do código-fonte, pode conter erros graves no código, abrangendo tanto a matemática aplicada quanto a física/tecnologia dos materiais envolvida, razão pela qual seus algoritmos podem apresentar falhas. **O usuário deve sempre utilizar outras ferramentas mais consolidadas no mercado ou conferir manualmente todos os resultados obtidos**, além de realizar ensaios físicos em laboratório (ABNT NBR 5738 e NBR 5739).
3. **Responsabilidade Exclusiva, Não Substituição e Embasamento Legal ("AS IS"):** O software é fornecido **"NO ESTADO EM QUE SE ENCONTRA" ("AS IS")**, com todas as suas falhas e sem garantias explícitas ou implícitas ([EULA Oficial](../source/assets/EULA/EULA_pt_BR.txt), Lei nº 9.609/1998 e Seções 15–16 da [GNU AGPLv3](../LICENSE), preservados os direitos irrenunciáveis da legislação consumerista aplicável). Caso o usuário decida utilizar exclusivamente este aplicativo como ferramenta definitiva de produção ou para uso profissional, em centrais dosadoras ou canteiros de obras, **todas as consequências serão de sua inteira e exclusiva responsabilidade**, não substituindo ensaios laboratoriais nem profissional legalmente habilitado com **ART/RRT** perante o **CREA/CAU** (**Leis nº 5.194/1966, nº 6.496/1977 e nº 12.378/2010**; **CDC, Lei nº 8.078/1990, art. 39, VIII**; **Código Civil, Lei nº 10.406/2002, arts. 186, 618 e 927**; **Código Penal, Decreto-Lei nº 2.848/1940, art. 256**), com integral isenção civil, criminal, administrativa e técnica do autor na extensão máxima permitida em lei.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details open>
<summary>Click to expand / collapse licensing in English</summary><br>

# Concrete Mix Designer — Licensing, Open Source Terms & Scope Clarification

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  
**Source Code License:** GNU Affero General Public License v3 (`AGPL-3.0-only`)  
**Author and Copyright Holder:** Fernando Nillsson Cidade  

---

## 1. Licensing Architecture Overview (Code vs. Reserved Docs vs. Free Store Binary)

**Concrete Mix Designer** (*Concrete Mix Design Module*) combines a strong-copyleft open-source license for source code, reserved copyright on original documentation and branding, and dedicated free binary terms for Microsoft Store distribution:

| Component | Regime / License | Governing Rules |
|---|---|---|
| **Source Code (Full Repository)** | [GNU AGPLv3 (`AGPL-3.0-only`)](../LICENSE) | Complete freedom to inspect, study, modify, clone, compile, redistribute, and even commercially distribute source-derived builds strictly under AGPLv3 strong-copyleft terms (Sections 4–7 & 13). |
| **Original Documentation, Institutional Texts & Brand (`source/assets/`, `docs/`, `README.md`, `MANUAL.md`, icons)** | **All Rights Reserved** ([COPYRIGHT](../source/assets/COPYRIGHT/COPYRIGHT%20AND%20TRADEMARK%20NOTICE_en_US.txt)) | Copyright reserved by Fernando Nillsson Cidade. Forks and derivative builds must author independent documentation, EULA, Privacy Policy, and visual identity without misappropriating the unregistered mark **Concrete Mix Designer™** or author's compliance texts. |
| **Third-Party Builds from Source** | GNU AGPLv3 (`AGPL-3.0-only`) | Neutral CMake build supported without reserved institutional assets/icons, under full deployer responsibility and AGPLv3 terms. |
| **Author's Official Free Microsoft Store Binary (MSIX)** | [Official EULA](../source/assets/EULA/EULA_en_US.txt) + [CLC](../source/assets/CLC/CLC_en_US.txt) + SALT | Distributed **100% free** by the author (`9PB3M1HPF8M4`). Prohibits paid commercial resale or brand misappropriation; explicitly preserves **LGPLv3 §4(d)(0)** Qt 6 debugging/relinking freedom and mandatory statutory consumer rights. |
| **Third-Party Libraries (Qt 6.12.0, SQLite 3, C++ Runtimes)** | GNU LGPL v3 / Public Domain / GPLv3 Runtime Exception | All diagrams are native pure QPainter (zero `Qt6Charts`/GPLv3-only dependency). Full upstream attribution in [`source/assets/NOTICES/`](../source/assets/NOTICES/NOTICE_en_US.txt) and [`source/assets/LICENSES/`](../source/assets/LICENSES/). |
| **External Contributions (PRs)** | [CLA + DCO](CLA.md#enus) | Contributors retain copyright while licensing submissions for both `AGPL-3.0-only` source and official free Store packaging. |

---

## 2. Open Source Rights (GNU AGPLv3)

All Concrete Mix Designer source code — covering the C++23 analytical core (`ConcreteStandards`, `AggregateOptimizer`, `MortarContentOptimizer`, `RegressionEngine`, `MixDesignCalculator`, `ProjectData`, `NormativeDatabase`), Qt 6.12.0 IPT diagrams (`QuadChartWidget`, `IptUnifiedDiagramWidget`), CLI utility (`concrete-mix-designer-cli.exe`), translation catalogs (`.ts`/`.qm`), modular automated test suites (`tests/`), and CMake presets — is licensed under the **GNU Affero General Public License v3 (AGPLv3)**:

```text
Concrete Mix Designer — IPT/EPUSP Experimental Concrete Mix Design Suite
Copyright (c) 2025-2026 Fernando Nillsson Cidade

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
```

---

## 3. Rights Boundary: Original Documentation, Brand & Institutional Assets

Original documentation (`README.md`, `MANUAL.md`, guides in `docs/` excluding `LICENSE` and applicable terms) and institutional compliance texts in `source/assets/` (`ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `MANUAL`, `NOTICES`, `PRIVACY_POLICY`, and `RELEASE`), plus original icons/logos, remain distinct from AGPLv3 source code:

1. **Original Purpose & Copyright Reservation:** Prepared by Fernando Nillsson Cidade to identify the official release and fulfill Microsoft Store compliance, privacy, and engineering-disclaimer expectations for free distribution. Copyright in these original texts and the unregistered mark **Concrete Mix Designer™** remains **reserved to the author**.
2. **Requirement for Forks & Derivative Builds:** Developers modifying or redistributing derivative builds under GNU AGPLv3 must **author and maintain their own documentation, EULA, Privacy Policy, and visual identity**, without reusing institutional compliance texts tied to Fernando Nillsson Cidade's identity or implying official endorsement (GNU AGPLv3 Sections 7(c) & 7(e)).
3. **Neutral Build Compatibility:** `CMakeLists.txt` and `SobreDialog` provide neutral AGPLv3 fallbacks so forks compile and run cleanly without reserved institutional assets or brand icons.
4. **Direct In-App Access:** End users can consult **License (`EULA`)**, **CLC / Licensing**, **Copyright**, **Notices**, **Privacy**, and all **10 full open-source and third-party license texts** directly inside the GUI (`Help > About the Concrete Mix Design Module`) via the `Full Licenses` dropdown selector.

---

## 4. Boundary with Author's Official Free Store Binary

1. **Independent Builds from Source (`AGPL-3.0-only`):** Any individual, university, or organization may clone the repository, inspect every calculation routine, compile (via **MSVC 14.52 x64** or **MinGW-w64 GCC 15.1.0** on Windows 10/11), modify, and commercially or non-commercially redistribute source builds under GNU AGPLv3 while replacing reserved author documentation and project marks (`"Concrete Mix Designer™"`, `"Módulo de Dosagem de Concreto"`).
2. **Official Microsoft Store Binary Package (`EULA` + `CLC`):** The digitally signed MSIX package published by the author on the Microsoft Store (`9PB3M1HPF8M4`) is **100% free** (zero fees or paid tiers) under the [Official EULA](../source/assets/EULA/EULA_en_US.txt) and [Liability Limitation Clauses (CLC)](../source/assets/CLC/CLC_en_US.txt), harmonizing with the Microsoft Store Standard Application License Terms (SALT). Third parties are not authorized to resell that official signed binary for profit.
3. **LGPLv3 Library Replacement Guarantee (Sections 4 & 4(d)(0)):** Pursuant to **GNU LGPL v3.0**, Qt 6.12.0 runtime libraries (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, `Qt6Sql.dll`, `Qt6OpenGL.dll`, `Qt6OpenGLWidgets.dll`, with zero `Qt6Charts.dll`) are linked dynamically alongside the binaries, expressly preserving the LGPLv3 Section 4(d)(0) right to debug, modify, replace, or relink compatible Qt 6 builds.

---

## 5. Microsoft Store MSIX Submission, Privacy & Support Checklist

This checklist summarizes the documentation mapping required by official Microsoft guidelines for MSIX apps (**Create App Submission**, **Support Info**, **Privacy Statement**, and **Microsoft Store Policies v7.20**):

| Partner Center Field | Repository Reference / Status | Operational Notes |
|---|---|---|
| **Category (Required)** | Suggested: *Utilities & tools* / *Education* (Engineering/Scientific) | Configure under *Properties*. |
| **Privacy Policy URL (Required for Desktop Bridge / `runFullTrust`)** | [`docs/privacy-policy.md`](privacy-policy.md#enus) and [`source/assets/PRIVACY_POLICY/Privacy_Policy_en_US.txt`](../source/assets/PRIVACY_POLICY/Privacy_Policy_en_US.txt) | Win32/`runFullTrust` apps require a privacy policy (Policy 10.5.1). **Microsoft does not provide a default policy and does not cover this app under Microsoft's Privacy Statement.** |
| **Website (Recommended)** | `https://github.com/fernandoncidade/Concrete_Mix_Designer_cpp` | Must point to the developer's own website — never to the Store listing URL. |
| **Customer Support (Recommended)** | `linceu_lighthouse@outlook.com` / GitHub Issues | **Microsoft does not provide customer support for this application**; the author (individual developer) offers voluntary best-effort support. |
| **Phone & Street Address** | Individual Developer (`Fernando Nillsson Cidade`) | Required only for business/company accounts offering products in France; optional for individual accounts. |
| **Restricted Capabilities (`runFullTrust`)** | Declared in [`library/AppxManifest.xml`](../library/AppxManifest.xml) | Identity `fernandoncidade.ConcreteMixDesigner`, aliases `concretemixdesign.exe` and `concrete-mix-designer-cli.exe`, operating 100% offline. Copy-paste justification below. |
| **Clean Uninstall (Policy 10.2.7)** | Declared in `README.md`, `privacy-policy.md`, and `EULA` | Clean removal via Windows Settings / Start Menu without residual background services. |
| **Store Listings (`pt-BR` and `en-US`)** | Directories [`images/interfaces/pt_BR/`](../images/interfaces/pt_BR) and [`images/interfaces/en_US/`](../images/interfaces/en_US) | Provide accurate description (Policy 10.1), 12 real screenshots per locale ready to upload, and MSIX logos. |
| **Keywords / Search Terms** | Maximum **7 unique terms** per language | Zero pricing claims and zero third-party brand names (Policy 10.1.3). |

### Ready-to-Paste Texts for Partner Center

- **Restricted Capability Justification (`runFullTrust` — Submission Options / Notes for Certification):**
  > *Concrete Mix Designer is a native Win32 C++23 / Qt 6.12.0 desktop Civil Engineering application using an embedded in-memory SQLite 3 database (:memory:) and standard Windows file Open/Save dialogs so users can save local `.cmdproj` studies and `.pdf`/`.html`/`.md`/`.png` technical mix-design reports and diagrams. It operates 100% offline with zero background services, zero drivers, and zero telemetry.*

- **Copyright & Trademark Info (`en-US`, max. 200 chars):**
  > `© 2025-2026 Fernando Nillsson Cidade. Open source GNU AGPLv3; official Microsoft Store binary under author EULA. Qt 6 (LGPLv3), SQLite (Public Domain).` *(151 chars)*

- **Suggested Keywords (`en-US`, up to 7 terms — Policy 10.1.3):**
  `Concrete Mix Design`, `IPT EPUSP`, `Civil Engineering`, `ABNT NBR`, `Dosage Diagram`, `Concrete Technology`, `Proportioning`

---

## 6. Free Auxiliary Scope, Maturity Limitations & Legal Disclaimer ("AS IS")

1. **Free Use as an Auxiliary Tool:** Because **Concrete Mix Designer** is a free application, the user may use it as they see fit as an **auxiliary computational tool** (for educational assistance, academic study, research, and result comparison), and **not as a definitive or final tool**.
2. **Production Immaturity and Mandatory Verification:** This application **is not yet mature enough to be taken to production or definitive professional use** because, due to its limitations, human flaws, and possible defects during source-code development, it may contain serious errors in its source code — encompassing both applied mathematics and underlying materials physics — as a result of which its algorithms may produce errors. **The user must always use other, more established tools in the market or manually verify all obtained results**, alongside physical laboratory testing (ABNT NBR 5738 and NBR 5739).
3. **Sole Responsibility, Non-Replacement, and Legal Grounding ("AS IS"):** The software is supplied **"AS IS"**, with all faults and without express or implied warranties ([Official EULA](../source/assets/EULA/EULA_en_US.txt), Brazilian Law No. 9.609/1998, and [GNU AGPLv3](../LICENSE) Sections 15–16, preserving non-waivable statutory consumer rights where applicable). Should the user decide to rely exclusively on this application as a definitive tool for production or professional use at batching plants or construction sites, **all resulting consequences shall be the user's sole and entire responsibility**, and outputs do not replace laboratory testing or oversight by a legally licensed engineer issuing **ART/RRT** before **CREA/CAU** (**Brazilian Laws No. 5.194/1966, No. 6.496/1977, and No. 12.378/2010**; **Consumer Defense Code, Law No. 8.078/1990, Art. 39, VIII**; **Civil Code, Law No. 10.406/2002, Arts. 186, 618, and 927**; **Penal Code, Decree-Law No. 2.848/1940, Art. 256**; or equivalent PE/CEng licensure in other jurisdictions), with complete civil, criminal, administrative, and technical exemption of the author to the maximum extent permitted by applicable law.

</details>
