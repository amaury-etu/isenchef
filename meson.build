project('isenchef', 'c',
  version : '0.1',
  default_options : ['warning_level=3'])

# Include directories
inc = include_directories('include')

# Define sources
sources = [
  'src/main.c',
  'src/args.c',
  'src/file.c',
  'src/encode.c',
  'src/cipher.c',
  'src/transform.c',
  'src/actions.c'
]

# Define the executable
executable('isenchef',
           sources : sources,
           include_directories : inc,
           install : false)