subdir('moves')

healthbar_parts_embed = custom_target('healthbar_parts.4bpp.h',
    output: [
        'healthbar_parts.4bpp',
        'healthbar_parts.4bpp.h',
    ],
    input: files('healthbar_parts.png'),
    command: [ nitrogfx_exe, '@INPUT@', '@OUTPUT0@', '-embed', 'sHealthbarPartsBitmap' ],
)


embed_headers += healthbar_parts_embed[1]

mega_button_img = custom_target('mega_button.4bpp.h',
    output: [
        'mega_button.4bpp',
        'mega_button.4bpp.h',
    ],
    input: files('mega_button.png'),
    command: [
        nitrogfx_exe, '@INPUT@', '@OUTPUT0@',
        '-embed', 'sMegaButtonBitmap'
    ],
)

mega_button_pal = custom_target('mega_button.gbapal.h',
    output: [
        'mega_button.gbapal',
        'mega_button.gbapal.h',
    ],
    input: files('mega_button.png'),
    command: [
        nitrogfx_exe, '@INPUT@', '@OUTPUT0@',
        '-embed', 'sMegaButtonPalette'
    ],
)

embed_headers += [mega_button_img[1], mega_button_pal[1]]
