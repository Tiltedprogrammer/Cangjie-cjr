  ((nil
    . ((eval
        . (setq-local eglot-server-programs
                      `(((c-mode c-ts-mode c++-mode c++-ts-mode)
                         ,(expand-file-name
                           "scripts/clangd"
                           (locate-dominating-file default-directory
  ".dir-locals.el")))))))))
