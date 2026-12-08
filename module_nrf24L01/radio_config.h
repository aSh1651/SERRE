/**
 * radio_config.h — Paramètres radio PARTAGÉS par les deux cartes
 * Greenhouse 4.0 — Projet 2A ENSEA
 *
 * ⚠ Ce fichier doit être STRICTEMENT identique sur la carte capteurs
 *   et sur la centrale. Une seule valeur différente = aucun paquet reçu.
 */
#ifndef RADIO_CONFIG_H
#define RADIO_CONFIG_H

/* Canal radio : fréquence = 2400 + RADIO_CANAL MHz.
 * 76 -> 2476 MHz : dans la bande ISM (2400-2483,5 MHz), au-dessus des
 * canaux Wi-Fi les plus utilisés (1, 6, 11) donc moins de perturbations. */
#define RADIO_CANAL          76

/* Adresse de la liaison (5 octets). Ici "GREEN" en ASCII.
 * Elle sert de "nom" au paquet : le récepteur ignore tout paquet
 * qui ne porte pas exactement cette adresse. */
#define RADIO_ADRESSE        { 'G', 'R', 'E', 'E', 'N' }

/* Débit : 1 Mbps (choix du Reporting 8 : meilleure sensibilité). */
#define RADIO_DEBIT          NRF24_1MBPS

/* Puissance d'émission. 0 dBm = maximum. Baisser à NRF24_PWR_M12
 * si les deux modules sont à quelques centimètres sur le bureau
 * (un signal trop fort peut saturer le récepteur). */
#define RADIO_PUISSANCE      NRF24_PWR_0DBM

/* Retransmissions automatiques (Enhanced ShockBurst) :
 * délai entre deux essais = (RADIO_ARD + 1) x 250 µs, nombre d'essais = RADIO_ARC */
#define RADIO_ARD            2      /* 750 µs */
#define RADIO_ARC            10     /* 10 retransmissions max */

/* Période d'envoi des mesures par la carte capteurs. */
#define RADIO_PERIODE_MS     2000

#endif /* RADIO_CONFIG_H */

