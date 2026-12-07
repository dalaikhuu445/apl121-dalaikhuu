# Тээврийн картын систем (Бие даалт №2)

## Сэдэв
Сэдэв 14 «Автобусны карт»-ыг №1-ээс үргэлжлүүлсэн.

**№2-т нэмэгдсэн зүйл:**
- олон карт (`Card` struct-ийн массив)
- цэс: карт нэмэх, цэнэглэх, суулт хасах, хайх, эрэмбэлэх
- файлд хадгалж, эхлэхэд ачаалах (`data/cards.txt`)
- №1-ийн тарифыг рекурсив функц болгосон
- буруу оролтод унахгүй (`fgets` + `strtol`), №1-ийн `return 1`-ийг арилгасан

## Шийдэх асуудал
Тээврийн картын эзэмшигчдийн үлдэгдэл, суултыг бүртгэж, программ хаагдсаны дараа ч хадгалах.

## Тариф
Эхний суулт 1000₮, дараагийн суулт бүр 500₮. Өдөрт дээд тал нь 20 суулт.

## Шаардлага ↔ функц
| # | Шаардлага | Хаана |
|---|---|---|
| 1 | struct ба массив | `Card`, `Card cards[MAX_CARDS]` |
| 2 | 5+ функц, прототип, main < 40 мөр | 16 функц, `main` ~24 мөр |
| 3 | switch + давталт цэс | `main` (`do...while(choice != 0)`) |
| 4 | string.h | `strcmp` (`findByOwner`), `strcpy`, `strlen`, `strcspn` (`readWord`) |
| 5 | хайлт, эрэмбэлэлт | `findById`, `findByOwner`, `searchMenu`; `sortByBalance` |
| 6 | рекурс | `rideCost` |
| 7 | заагчаар өөрчлөх | `rechargeCard(Card *)`, `payRides(Card *)`, `addCard(..., int *count)`, `sortByBalance(Card *)` |
| 8 | файл | `loadCards` (`fopen`, `fscanf`), `saveCards` (`fprintf`) |
| 9 | буруу оролт | `readInt`, `readWord` |

## Жишээ гаралт
```
Ачаалсан карт: 2
ID       Ezemshigch       Turul      Uldegdel   Suult    Tulsun
102      Sara             regular    9500       20       10500
101      Bat_Erdene       student    6000       3        2000
```
