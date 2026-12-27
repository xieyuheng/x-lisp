---
title: cell complex
author: xieyuheng
date: 2026-12-25
---

# define-object-type

可以设计一个 `define-object-type` 语法。

一种简单的 OOP 语法，不支持继承，
声明构造函数，直接返回用 array 所代表的 object，
然后生成每个 field 的访问函数。

并且可以完全融入 meta-lisp 的类型系统，
而不依赖动态类型语言的属性。

与 `define-struct-type` 不同，
在 `define-object-type` 中 field 之间可以有依赖关系，
也就是构造器在构造后面的 field 时，
要依赖前面的 field 的值。

这就很适合用来定义 cell complex。

# make-torus

辅助性的 endpoints 构造子：

```meta-lisp
(define-object-type endpoints-t
  (make-endpoints)

  (define start (make-cell 0 (make-empty)))
  (define end (make-cell 0 (make-empty)))

  (provide
    (endpoints-start start cell-t)
    (endpoints-end end cell-t)))
```

构造子带有参数的 complex 构造器 `make-polygon`：

```meta-lisp
(define-object-type polygon-t
  (make-polygon (n int-t))

  (define points
    (list-map (list-range n)
      (lambda (i)
        (make-cell 0 (make-empty)))))

  (define (point i) (list-get points i))

  (define edges
    (list-map (list-range n)
      (lambda (i)
        (define an-edge (make-cell 1 (make-endpoints)))
        (let ((dom (boundary an-edge)))
          (attach (endpoints-start dom) (point i))
          (attach (endpoints-end dom)
            (point (modulo (add1 i) n))))
        an-edge)))

  (define (edge i j)
    (assert-equal (modulo (add1 i) n) (modulo j n))
    (list-get edges (modulo i n)))

  (provide
    (polygon-point point (-> int-t cell-t))
    (polygon-edge edge (-> int-t int-t cell-t))))
```

描述 edge 之间粘贴的辅助函数：

```meta-lisp
(define (attach-edge source target)
  (attach source target)
  (let ((dom (boundary source))
        (cod (boundary target)))
    (attach (endpoints-start dom) (endpoints-start cod))
    (attach (endpoints-end dom) (endpoints-end cod))))

(define (attach-edge-inv source target)
  (attach source target)
  (let ((dom (boundary source))
        (cod (boundary target)))
    (attach (endpoints-start dom) (endpoints-end cod))
    (attach (endpoints-end dom) (endpoints-start cod))))
```

torus 构造器：

```meta-lisp
(define-object-type torus-t
  (make-torus)

  (define origin (make-cell 0 (make-empty)))

  (define toro (make-cell 1 (make-endpoints)))
  (let ((dom (boundary toro)))
    (attach (endpoints-start dom) origin)
    (attach (endpoints-end dom) origin))

  (define polo (make-cell 1 (make-endpoints)))
  (let ((dom (boundary polo)))
    (attach (endpoints-start dom) origin)
    (attach (endpoints-end dom) origin))

  (define spoke (make-cell 2 (make-polygon 4)))
  (let ((dom (boundary spoke)))
    (attach (polygon-point dom 0) origin)
    (attach (polygon-point dom 1) origin)
    (attach (polygon-point dom 2) origin)
    (attach (polygon-point dom 3) origin)

    (attach-edge (polygon-edge dom 0 1) toro)
    (attach-edge (polygon-edge dom 1 2) polo)
    (attach-edge-inv (polygon-edge dom 2 3) toro)
    (attach-edge-inv (polygon-edge dom 3 0) polo))

  (provide
    (torus-origin origin cell-t)
    (torus-toro toro cell-t)
    (torus-polo polo cell-t)
    (torus-spoke spoke cell-t)))
```
