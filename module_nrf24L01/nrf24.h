/**
 * nrf24.h — Driver nRF24L01(+) pour STM32 HAL
 * Greenhouse 4.0 — Projet 2A ENSEA
 *
 * Mode utilisé : Enhanced ShockBurst, payload de taille fixe, pipe 0,
 * CRC 16 bits, auto-acquittement. Commun aux deux cartes.
 */
#ifndef NRF24_H
#define NRF24_H

#include "main.h"      /* HAL + noms de broches générés par CubeMX */
#include <stdint.h>
#include <stdbool.h>

/* ---- Registres (datasheet §9) ---- */
#define NRF_REG_CONFIG       0x00
#define NRF_REG_EN_AA        0x01
#define NRF_REG_EN_RXADDR    0x02
#define NRF_REG_SETUP_AW     0x03
#define NRF_REG_SETUP_RETR   0x04
#define NRF_REG_RF_CH        0x05
#define NRF_REG_RF_SETUP     0x06
#define NRF_REG_STATUS       0x07
#define NRF_REG_OBSERVE_TX   0x08
#define NRF_REG_RPD          0x09
#define NRF_REG_RX_ADDR_P0   0x0A
#define NRF_REG_TX_ADDR      0x10
#define NRF_REG_RX_PW_P0     0x11
#define NRF_REG_FIFO_STATUS  0x17
#define NRF_REG_DYNPD        0x1C
#define NRF_REG_FEATURE      0x1D

/* ---- Bits du registre STATUS (événements signalés par IRQ) ---- */
#define NRF_STATUS_RX_DR     (1u << 6)   /* paquet reçu                    */
#define NRF_STATUS_TX_DS     (1u << 5)   /* paquet envoyé ET acquitté      */
#define NRF_STATUS_MAX_RT    (1u << 4)   /* échec après toutes les retrans. */

typedef enum { NRF24_1MBPS, NRF24_2MBPS, NRF24_250KBPS } NRF24_Debit;
typedef enum { NRF24_PWR_M18 = 0, NRF24_PWR_M12, NRF24_PWR_M6, NRF24_PWR_0DBM } NRF24_Puissance;

typedef enum {
    NRF24_OK = 0,      /* envoyé et acquitté par le récepteur              */
    NRF24_MAX_RT,      /* aucun ACK reçu : récepteur absent / hors portée   */
    NRF24_TIMEOUT      /* le module ne répond pas : câblage, alim, IRQ ?    */
} NRF24_Resultat;

/* Tout ce qui décrit UN module : son SPI et ses 3 broches de contrôle. */
typedef struct {
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *csn_port; uint16_t csn_pin;
    GPIO_TypeDef *ce_port;  uint16_t ce_pin;
    GPIO_TypeDef *irq_port; uint16_t irq_pin;
    uint8_t taille_payload;           /* rempli par nrf24_init */
} NRF24_t;

/* Configuration complète. Renvoie false si le module ne répond pas en SPI. */
bool nrf24_init(NRF24_t *dev, uint8_t canal, NRF24_Debit debit, NRF24_Puissance pwr,
                uint8_t ard, uint8_t arc, const uint8_t adresse[5], uint8_t taille_payload);

void nrf24_set_tx_mode(NRF24_t *dev);   /* carte capteurs */
void nrf24_set_rx_mode(NRF24_t *dev);   /* centrale       */

/* Émission bloquante (quelques ms max). data = taille_payload octets. */
NRF24_Resultat nrf24_send(NRF24_t *dev, const void *data);

/* Réception */
bool nrf24_available(NRF24_t *dev);
void nrf24_read(NRF24_t *dev, void *data);

/* Accès bas niveau / diagnostic */
uint8_t nrf24_read_reg(NRF24_t *dev, uint8_t reg);
void    nrf24_write_reg(NRF24_t *dev, uint8_t reg, uint8_t val);
uint8_t nrf24_get_status(NRF24_t *dev);
bool    nrf24_is_connected(NRF24_t *dev);
uint8_t nrf24_lost_packets(NRF24_t *dev);    /* PLOS_CNT (0..15)          */
uint8_t nrf24_last_retries(NRF24_t *dev);    /* ARC_CNT du dernier paquet  */
void    nrf24_print_config(NRF24_t *dev);    /* affiche les registres (printf) */

#endif /* NRF24_H */

