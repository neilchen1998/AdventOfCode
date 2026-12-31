```mermaid
flowchart TD
    A(["Backtrack()"]) --> B["Calculate remainingArea"]
    B --> C{"Remaining shape has<br/>no available placements?"}

    C -->|Yes| FAIL["Return false"]
    C -->|No| D{"remainingArea == 0?"}

    D -->|Yes| SUCCESS["Return true"]
    D -->|No| E["Count free cells"]

    E --> F{"remainingArea > freeCells?"}
    F -->|Yes| FAIL
    F -->|No| G["Generate state key"]

    G --> H{"State already<br/>in _failed?"}
    H -->|Yes| FAIL
    H -->|No| I["Initialize bestCell and bestMoves"]

    I --> J["Iterate over uncovered cells"]
    J --> K["Find valid placements covering cell"]

    K --> L{"Any valid moves?"}

    L -->|No| M["Temporarily mark cell occupied"]
    M --> N["Backtrack()"]
    N --> O{"Solved?"}
    O -->|Yes| SUCCESS
    O -->|No| P["Restore cell and cache failed state"]
    P --> FAIL

    L -->|Yes| Q["Compare move count with bestMoves"]
    Q --> R{"Only one best move?"}
    R -->|Yes| S["Stop cell search"]
    R -->|No| T{"More uncovered cells?"}
    T -->|Yes| J
    T -->|No| U["Try bestMoves"]

    S --> U
    U --> V["For each candidate placement"]
    V --> W["Decrement remaining count"]
    W --> X["ApplyPlacement()"]
    X --> Y["Backtrack()"]

    Y --> Z{"Solved?"}
    Z -->|Yes| SUCCESS
    Z -->|No| AA["RemovePlacement()"]
    AA --> AB["Restore remaining count"]
    AB --> AC{"More placements?"}
    AC -->|Yes| V
    AC -->|No| AD["Try leaving bestCell empty"]

    AD --> AE["Mark bestCell occupied"]
    AE --> AF["Backtrack()"]
    AF --> AG{"Solved?"}
    AG -->|Yes| SUCCESS
    AG -->|No| AH["Restore bestCell"]
    AH --> AI["Insert state into _failed"]
    AI --> FAIL

    SUCCESS(["Return true"])
    FAIL(["Return false"])
```
