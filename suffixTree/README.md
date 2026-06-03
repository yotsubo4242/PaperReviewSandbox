# suffixTree

Ukkonen 法で単一文字列の suffix tree を構築する C 実装です。

## Build

```sh
make
```

## Run

```sh
./suffix_tree banana ana nan na
```

最初の引数が構築対象の文字列、2 個目以降が検索したいパターンです。

## Example
```txt
$> ./suffix_tree apple pe ple pl pple

Suffix tree for: apple
[5] (end)
[0] apple (end)
[4] e (end)
[3] le (end)
[-1] p
  [2] le (end)
  [1] ple (end)
contains("pe") = false
contains("ple") = true
contains("pl") = true
contains("pple") = true
```

```txt
$> ./suffix_tree banana an na a banana apple 

Suffix tree for: banana
[6] (end)
[-1] a
  [5] (end)
  [-1] na
    [3] (end)
    [1] na(end)
[0] banana(end)
[-1] na
  [4] (end)
  [2] na(end)
contains("an") = true
contains("na") = true
contains("a") = true
contains("banana") = true
contains("apple") = false
```
