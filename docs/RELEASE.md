# Gerar versoes Windows e Linux

O workflow `.github/workflows/release.yml` compila Release x64 em Ubuntu 24.04 e Windows Server 2022. O executavel Windows usa MSVC com runtime estatico; o jogador nao precisa instalar o compilador. Ambos exigem ambiente grafico com OpenGL 3.3. O Linux ainda usa bibliotecas do sistema, portanto o pacote nao garante compatibilidade com toda distribuicao, especialmente sistemas anteriores ao Ubuntu 24.04.

O Premake Linux incluido no repositorio exige glibc 2.38 ou superior. O runner Ubuntu 24.04 fornece glibc 2.39; o Ubuntu 22.04 nao atende a esse requisito. Se uma execucao antiga apresentar `GLIBC_2.38 not found`, envie a configuracao corrigida e inicie uma nova execucao por **Run workflow** na branch atualizada. Reexecutar o job antigo utiliza a configuracao do commit antigo.

## Primeiro teste, sem publicar

1. Envie esta configuracao para a branch principal do repositorio com commit e push.
2. No GitHub, abra **Actions → Pacotes Windows e Linux → Run workflow** e escolha a branch.
3. Aguarde os dois builds. Abra a execucao e baixe os dois arquivos em **Artifacts**. O GitHub fornece um ZIP externo; extraia-o para encontrar o pacote do jogo.
4. Extraia o pacote do jogo inteiro, mantendo `resources/` ao lado do executavel.

Linux, na pasta extraida:

```sh
./rogue-like
```

Para testar o pacote Windows no Linux, com Wine instalado, na pasta extraida:

```sh
wine rogue-like.exe
```

Confira menus, imagens, audio, movimento, mira, recarga, mudancas de sala e uma partida no modo autonomo. Wine ajuda a detectar problemas, mas a validacao final deve incluir Windows real ou uma VM com aceleracao grafica. O workflow executa a suite de regressao no Linux; compilar no runner Windows nao equivale a testar a interface Windows.

Nao mova somente o executavel: ele precisa dos arquivos da pasta `resources/`. Os pacotes incluem os recursos e as licencas de Raylib e dos sons. O script `scripts/package.sh` continua gerando o pacote de fontes para entrega academica; os pacotes de jogadores sao gerados por `python3 scripts/package-release.py` depois de compilar Release.

## Criar a versao depois de testar

Com as alteracoes commitadas e enviadas, escolha uma tag ainda inexistente:

```sh
git tag -a v1.0.0 -m "Primeira versao"
git push origin v1.0.0
```

A tag inicia os builds novamente. Se ambos passarem, o workflow cria uma **release em rascunho**, com `rogue-like-windows-x64.zip` e `rogue-like-linux-x64.tar.gz`. Abra **Releases**, revise o rascunho e publique quando estiver pronto. A execucao manual apenas disponibiliza os pacotes em Actions, sem criar release. Nao precisa cadastrar um token pessoal: o job de release usa o `GITHUB_TOKEN` do proprio workflow com permissao de escrita em conteudo.

Se Actions estiver desabilitado no repositorio, habilite em **Settings → Actions → General**. Politicas da organizacao podem restringir actions ou permissoes. Se algum build falhar, abra o passo vermelho para consultar o erro; nao publique os pacotes dessa execucao.

O Premake baixa a Raylib de `master`, como na compilacao local existente. Uma mudanca futura nessa dependencia pode exigir ajustes e nova validacao dos dois builds.

Referencias: [artifacts do GitHub Actions](https://github.com/actions/upload-artifact), [release em rascunho pelo GitHub CLI](https://cli.github.com/manual/gh_release_create), [Wine](https://www.winehq.org/about/).
