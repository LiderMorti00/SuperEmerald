#!/usr/bin/env python3
"""Spanish plural forms for item names.

usage: python3 tools/loc/item_plurals.py            # list ITEM, name, plural
       python3 tools/loc/item_plurals.py --write    # also fill the pluralName rows of
                                                    # items.h.csv and rewrite src/data/item_plurals_es.h
The Spanish build uses src/data/item_plurals_es.h for every quantity above one
("5 Pociones", "3 Bayas Aranja"); names not in the table get a plain "s".
To fix one plural, edit the pluralName row in localization/text/src/data/items.h.csv
(add the row's es text even if the English has no pluralName: the table prefers it),
or the word lists below, and run --write again.
"""
import csv, os, re, sys, unicodedata
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HEAD_ONLY = {'Baya','Gema','Tabla','Menta','Teralito','Disco','Carta','Fósil','Llave','Piedra','Pluma','Incienso',
             'Abono','Bonguri','Confite','Mochi','Semilla','Parte','Cinta','Gragea','Escama','Néctar','Hierba','Polvo',
             'Caramelo','Amuleto','Roca','Brazal','Banda','Garra','Orbe','Máscara','Flauta','Manzana','Bola','Pañuelo',
             'Ticket','Bono','Billete','Pase','Cristal','Placa','Caja','Tarjeta','Mapa','Carne','Ala','Ingrediente',
             'Cuerda','Pokédex','Bufanda','Botella','Vale','Moneda','Chaleco','Seguro','Botón','Lazo','Cascabel','Huevo','Puño','Rocío','Colmillo','Diente','Trozo','Sal','Concha','Rama','Galleta','Malasada','Barrita','Crepe','Leche','Raíz','Cápsula','Parche','Caramelo','Cola','Seta','Mochila','Escudo','Espada','Tetera','Fragmento','Pieza','Musgo','Cinto','Pesa','Lente','Franja','Garra'}
ADJ = {'Máxima','Máximo','Total','Grande','Rara','Raro','Pequeño','Pequeña','Dulce','Fresca','Fresco','Vieja','Viejo',
       'Extraño','Extraña','Blanca','Blanco','Negra','Negro','Roja','Rojo','Azul','Verde','Amarilla','Amarillo',
       'Mixto','Mixta','Dura','Duro','Brillante','Lunar','Solar','Solares','Afilada','Afilado','Mística','Místico',
       'Oscura','Oscuro','Húmeda','Húmedo','Lisa','Liso','Ligero','Ligera','Pesada','Pesado','Suave','Plateado','Plateada',
       'Dorada','Dorado','Elegida','Experta','Rápida','Rápido','Antigua','Antiguo','Especial','Rara','Concentrada','Morado','Morada','Ácida','Lento','Lenta','Puro','Pura','Marino','Marina','Floral','Firme','Alegre','Seria','Audaz','Recio','Recia','Grueso','Gruesa','Férrea','Plúmbea','Agudo','Aguda','Fina','Fino','Afiladas','Venenosa','Torcida','Única','Luminosa','Metálico','Helada','Helado','Oxidada','Oxidado','Agrietada','Rota','Sagrada','Fragante','Evolutivo','Dentado','Protectora','Bucal','Brillante','Mística','Tóxica','Pétrea','Pradal','Psíquica','Eléctrica','Eterna','Oval','Total','Huraña','Pícara','Osada','Agitada','Floja','Relajada','Modesta','Afable','Alocada','Mansa','Serena','Amable','Cauta','Grosera','Miedosa','Activa','Ingenua','Plateada','Fértil','Fijador','Fructífero','Insólito','Bella','Terrible','Fuerte','Mental','Tropical','Fabulosa','Veloz'}
INVARIANT = {'Zinc','Hierro','Calcio','Miel','Restos','Revestimiento'}
def strip_acc(s):
    return ''.join(c for c in unicodedata.normalize('NFD', s) if unicodedata.category(c) != 'Mn')
def plw(w):
    if w in INVARIANT or not w or not w[-1].isalpha() or w.isupper() or re.search(r'[A-Z]{2,}$', w):
        return w
    if w.endswith(('s','x')): return w
    last = w[-1]
    if last in 'aeiouáéó': return w + 's'
    if last in 'íú': return w + 'es'
    if last == 'z': return w[:-1] + 'ces'
    if re.search(r'[áéíóú][n]$', w): return w[:-2] + strip_acc(w[-2]) + 'nes'
    if last == 'y': return w + 's'
    return w + 'es'
VERBS = re.compile(r'^(Revivir|Despertar|Restaurar|Repartir|Antiquemar|Antiderretir|Antiparalizador?)\b')
NOUNS = {'Fuego','Agua','Trueno','Hoja','Hielo','Día','Noche','Alba','Lucha','Veneno','Tierra','Bicho','Roca','Fantasma',
         'Dragón','Acero','Hada','Normal','Planta','Volador','Siniestro','Psíquico','Eléctrico','Llama','Linfa','Cielo',
         'Terror','Draco','Duende','Corazón','Espíritu','Energía','Curación','Habilidad','Furia','Lava','Deseo','Cardumen',
         'Imán','Imagen','Yantra','Cometa','Asalto','Atadura','Milagro','Electro','Bruma','Experto','Amuleto','Aguante','Intelecto','Mente','Sorpresa','Sombra','Sueño','Retro','Ola','Madera','Puerto','Oval','Eterna','Terrible','Naranja','Rosa','Plus','Maxi','Aroma','Estelar','Moomoo'}
def is_adj(w):
    if w in ADJ: return True
    if w in NOUNS: return False
    return bool(re.search(r'(ado|ada|ido|ida|oso|osa|ico|ica|ivo|iva|ble|ante|ente|ar|al|ño|ña|ojo|oja|illo|illa|anco|anca|egro|egra|ul|de|ada|ena|eno|ua|uo|ta|to|ra|ro|sa|za|ca|da|ga|ja|ma|na|va|ya)$', w)) and w[0].isupper() and not w.isupper()
def plural(name):
    if VERBS.match(name): return name
    if re.fullmatch(r'(MT|MO|DT)\d+', name): return name
    ws = name.split(' ')
    if len(ws) == 1: return plw(name)
    if ws[-1] == 'Ball': return name + 's'
    if ws[0] == 'Poké' or ws[0] == 'Gran': return ' '.join(ws[:-1] + [plw(ws[-1])])
    out = [plw(ws[0])]
    after_de = False
    for w in ws[1:]:
        if w in ('de', 'del'): after_de = True
        ok = (w in ADJ) if ws[0] in HEAD_ONLY else is_adj(w)
        out.append(plw(w) if ok and not after_de and len(w) > 2 else w)
    return ' '.join(out)
def table(root):
    rows = list(csv.DictReader(open(f'{root}/localization/text/src/data/items.h.csv', encoding='utf-8')))
    over = {}
    for r in rows:
        k = r['key']
        if k.endswith('].pluralName') and r['es']:
            over[k[1:-len('].pluralName')]] = r['es']
    out = []
    for r in rows:
        if r['key'].endswith('].name'):
            item = r['key'][1:-len('].name')]
            n = r['es'] or r['en']
            out.append((item, n, over.get(item, plural(n))))
    return out
def write(root):
    path = f'{root}/localization/text/src/data/items.h.csv'
    rows = list(csv.DictReader(open(path, encoding='utf-8', newline='')))
    gen = {item: p for item, n, p in table(root)}
    for r in rows:
        k = r['key']
        if k.endswith('].pluralName') and not r['es']:
            r['es'] = gen[k[1:-len('].pluralName')]]
    w = csv.DictWriter(open(path, 'w', encoding='utf-8', newline=''), fieldnames=list(rows[0].keys()), lineterminator='\n')
    w.writeheader(); w.writerows(rows)
    lines = ['// Generated by tools/loc/item_plurals.py from localization/text/src/data/items.h.csv.',
             '// Spanish plural item names; items not listed get their name plus "s".', '']
    for item, n, p in table(root):
        if p != n + 's':
            lines.append('[%s] = COMPOUND_STRING("%s"),' % (item, p.replace('"', '\\"')))
    open(f'{root}/src/data/item_plurals_es.h', 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
if __name__ == '__main__':
    if '--write' in sys.argv:
        write(ROOT)
    else:
        for item, n, p in table(ROOT):
            print(item, n, p, sep='\t')
