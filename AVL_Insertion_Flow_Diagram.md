```mermaid
flowchart TD
    A([Start: Insert Key]) --> B{Is Current Node Null?}
    B -- Yes --> C[Create New Node with Height = 1]
    C --> Z([Return Node])
    B -- No --> D{Compare Key with Node.key}
    D -- "Key < Node.key" --> E[Recursively Insert into Left Subtree]
    D -- "Key > Node.key" --> F[Recursively Insert into Right Subtree]
    D -- "Key == Node.key" --> Z
    E --> G[Update Node Height:<br/>1 + max height left, height right]
    F --> G
    G --> H[Calculate Balance Factor BF:<br/>height left - height right]
    H --> I{Is Node Unbalanced?<br/>BF > 1 or BF < -1}
    I -- "No (-1 <= BF <= 1)" --> Z
    I -- "Yes: BF > 1 (Left-Heavy)" --> J{Key < Left.key?}
    J -- Yes: LL Case --> K[Perform Right Rotation]
    J -- No: LR Case --> L[Left Rotate Left Child,<br/>then Right Rotate Node]
    I -- "Yes: BF < -1 (Right-Heavy)" --> M{Key > Right.key?}
    M -- Yes: RR Case --> N[Perform Left Rotation]
    M -- No: RL Case --> O[Right Rotate Right Child,<br/>then Left Rotate Node]
    K --> Z
    L --> Z
    N --> Z
    O --> Z
```
