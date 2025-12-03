import logging

def lire_element(e):
    logging.warning(f"Lecture de {e}")

    (a,b) = e.split('-')

    return (a,b)


def lire_probleme():
    line = input()

    elements = line.split(',')

    rngs = []

    for e in elements:
        rng = lire_element(e)
        rngs.append(rng)

    return rngs



def is_valide_wrong(id):
    string = str(id)

    dico = {}

    for c in string:
        if c in dico:
            dico[c] += 1
        else:
            dico[c] = 1

    valide = False

    # ici faire la fausse verification
    return True


def is_valide(id):
    string = str(id)
    l = len(string)

    if l % 2 == 1:
        return True

    left = string[0:l//2]
    right = string[l//2:]

    return left != right


def is_valide_long(id, n):
    string = str(id)
    l = len(string)

    if l % n != 0:
        return True

    first = string[0:n]

    for i in range(1, l//n):
        extrait = string[i*n : (i+1)*n]

        if first != extrait:
            return True

    return False


def is_valide_p2(id):
    string = str(id)
    l = len(string)

    mid = l // 2

    # n est la taille d'une sous-sequence
    for n in range(1, mid+1):
        if not is_valide_long(id, n):
            return False

    return True


def analyse_intervale(interv, part2):
    a,b = interv

    fun_valide = is_valide_p2 if part2 else is_valide

    count = 0

    for id in range(int(a), int(b)+1):
        if not fun_valide(id):
            print(f"Invalide dans {interv}: {id}")
            count += id

    return count




def trouve_invalides(p, part2=False):

    inv = 0
    for interv in p:
        inv += analyse_intervale(interv, part2)

    return inv









if __name__=="__main__":

    p = lire_probleme()

    print(p)

    res = trouve_invalides(p)
    # assert(res == 1227775554)
    print(f"Il y a {res} ids invalides")

    res = trouve_invalides(p, part2=True)
    print(f"Il y a {res} ids invalides pour part 2")

    print("il en manque", 4174379265-4174378023)

    assert(res == 4174379265)




