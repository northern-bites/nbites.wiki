;;; Modes I want
(ido-mode)
(global-auto-revert-mode)



;;; We define modes for c++, python, and java
(defun robocup-c++-mode ()
  "C++ mode made to fit the way I like it."
  (interactive)
  (c++-mode)
  ;(c-subword-mode) ; Uncomment to treat camelText words as separate
  (c-set-style "K&R")
  (setq tab-width 4)
  (setq c-basic-offset 4))

(defun robocup-python-mode ()
  (interactive)
  (python-mode)
  ;(c-subword-mode) ; Uncomment to treat camelText words as separate
  (setq tab-width 4)
  (setq c-basic-offset 4)
  (when (load "flymake" t)
    (defun flymake-pyflakes-init ()
      (let* ((temp-file (flymake-init-create-temp-buffer-copy
			 'flymake-create-temp-inplace))
	     (local-file (file-relative-name
			  temp-file
			  (file-name-directory buffer-file-name))))
	(list "pyflakes" (list local-file))))

    (add-to-list 'flymake-allowed-file-name-masks
		 '("\\.py$" flymake-pyflakes-init)))

  (add-hook 'find-file-hook 'flymake-find-file-hook))

(defun robocup-java-mode ()
  (interactive)
  (java-mode)
  ;(c-subword-mode) ; Uncomment to treat camelText words as separate
  (setq tab-width 4)
  (setq c-basic-offset 4))

;;; We set the robocup modes as default for the appropraite files
;;;
;;; To make this apply only in robocup directories add a path to the settings
;;; i.e. ("~/src/robocup/.*\\.cpp$" . robocup-c++-mode)
(setq auto-mode-alist (append '(("\\.cpp$" . robocup-c++-mode)
				("\\.cc$" . robocup-c++-mode)
				("\\.hpp$" . robocup-c++-mode)
				("\\.h$" . robocup-c++-mode)
				("\\.py$" . robocup-python-mode)
				("\\.java$" . robocup-java-mode)
				) auto-mode-alist))
;;; This makes trailing whitespace be highlighted
(setq-default show-trailing-whitespace t)

;; Highlight lines over 80 characters
(add-hook 'c-mode-common-hook
  (lambda ()
    (font-lock-add-keywords nil
      '(("^[^\n]\\{80\\}\\(.*\\)$" 1 font-lock-warning-face t)))))
(custom-set-variables
  ;; custom-set-variables was added by Custom.
  ;; If you edit it by hand, you could mess it up, so be careful.
  ;; Your init file should contain only one such instance.
  ;; If there is more than one, they won't work right.
 '(inhibit-startup-screen nil)
 '(initial-buffer-choice t)
 '(transient-mark-mode (quote (only . t))))
(custom-set-faces
  ;; custom-set-faces was added by Custom.
  ;; If you edit it by hand, you could mess it up, so be careful.
  ;; Your init file should contain only one such instance.
  ;; If there is more than one, they won't work right.
 )
