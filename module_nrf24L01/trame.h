
#ifndef TRAME_H
#define TRAME_H

#include <stdint.h>

#define TRAME_VERSION  1


#define ETAT_DHT11     (1u << 0) /*00001*/
#define ETAT_PT100     (1u << 1) /*00010*/
#define ETAT_IDUINO    (1u << 2)/*00100*/
#define ETAT_MHZ16     (1u << 3)/*01000*/
#define ETAT_TEMT6000  (1u << 4)/*10000*/

/* "packed" : pas d'octets de remplissage entre les champs, pour que la
 * trame fasse exactement la même taille et la même disposition partout. */
typedef struct __attribute__((packed)) {
    uint8_t  version;     /* TRAME_VERSION                              */
    uint8_t  numero;      /* +1 à chaque envoi -> détection des pertes   */
    int16_t  temp_air;    /* DHT11, en 0,1 °C   (215 = 21,5 °C)          */
    uint8_t  hum_air;     /* DHT11, en %                                 */
    int16_t  temp_sol;    /* PT100, en 0,1 °C                            */
    uint16_t hum_sol;     /* IDUINO, en 0,1 %                            */
    uint16_t co2;         /* MH-Z16, en ppm                              */
    uint16_t lux;         /* TEMT6000, en lux                            */
    uint8_t  etat;        /* bits ETAT_xxx                               */
    uint8_t  checksum;    /* XOR de tous les octets précédents           */
} Trame_t;                /* = 15 octets                                 */

/* Le nRF24 transporte au maximum 32 octets par paquet :
 * le compilateur refuse de compiler si on dépasse un jour. */
_Static_assert(sizeof(Trame_t) <= 32, "Trame_t depasse 32 octets");

/* Checksum : XOR de tous les octets sauf le dernier.
 * Le nRF24 vérifie déjà un CRC matériel ; ce checksum protège en plus
 * contre une incohérence de version de structure entre les deux cartes. */
static inline uint8_t trame_checksum(const Trame_t *t)
{
    const uint8_t *o = (const uint8_t *)t;
    uint8_t c = 0;
    for (uint32_t i = 0; i < sizeof(Trame_t) - 1; i++) c ^= o[i];
    return c;
}

#endif /* TRAME_H */

