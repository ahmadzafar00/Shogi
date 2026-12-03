# Shogi
Making A Shogi Japanese Game, Similiar to Chess but way more fun in building ;)

I have made the visual BOARD in SFML 3 using simple square shape and printing the shape throrugh iterating full array :) . 

Piece Movement

I have Implemented the basic movement logic for all eight Shogi pieces:
- Pawn: Moves one square forward.
- Lance: Moves any number of squares forward if the path is clear.
- Knight: Moves two squares forward and one square sideways and it can jump over other pieces.
- Silver General: Moves one square diagonally or one square forward.
- Gold General: Moves one square forward, sideways, or diagonally forward and one square backward but it cant move diagonally backward. 
- King: Moves one square in any direction.
- Rook: Moves any number of squares horizontally or vertically if the path is clear.
- Bishop: Moves any number of squares diagonally if the path is clear.

Movement Validation:
- Checks whether the selected piece belongs to the current player.
- Prevents moving outside the board and doesnt select empty spaces outside the board.
- Prevents moving onto a square occupied by the same player's piece by changing the selection to the piece clicked upon.
- Checks whether the movement follows the selected piece's rules.
- Checks for blocking pieces in the path of the Lance, Rook, and Bishop by using pathclear function.


Contributer Hadi...


Captured Pieces:
- Captured Pieces are not displayed on either sides of the board one is for Sente and other is for Gote.

Check for King:
- Added check for King so that No other move will be made if the King is in a Check state.


Contrubuter Hadi :3
