# Comandos de la shell

## Sintaxis básica

```text
comando [subcomando] [argumentos]
```

## Diagnóstico

```text
help
info
ps
uptime
mem
stack [task_id]
irq
```

## Tareas

```text
task list
task suspend <id>
task resume <id>
task kill <id>
task sleep <ticks>
```

## Matemáticas

```text
calc <a> + <b>
calc <a> - <b>
calc <a> * <b>
calc <a> / <b>
pow <base> <exponente>
sqrt <valor>
```

## Trabajos asincrónicos

```text
math submit add <a> <b>
math submit sub <a> <b>
math submit mul <a> <b>
math submit div <a> <b>
math submit pow <base> <exponente>
math submit sqrt <valor>
jobs
result <job_id>
```

## Benchmarks

```text
benchmark context <iteraciones>
benchmark add <iteraciones>
benchmark mul <iteraciones>
benchmark div <iteraciones>
benchmark pow <iteraciones>
benchmark sqrt <iteraciones>
```

## Display

```text
display status
display clear
display page system
display page tasks
display page math
display on
display off
```

## Ejemplos de errores

```text
ERR 100: comando desconocido
ERR 101: cantidad de argumentos inválida
ERR 200: división entre cero
ERR 201: raíz real no definida
ERR 202: desbordamiento
ERR 300: trabajo inexistente
ERR 400: display no disponible
```
